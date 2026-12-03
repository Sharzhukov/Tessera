"""Publish a draft-first prerelease from an already successful, trusted CI run."""

import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys
from urllib.error import HTTPError
from urllib.parse import quote
from urllib.request import HTTPRedirectHandler, Request, build_opener


SUFFIXES = ("linux-x86_64.tar.gz", "macos-universal.tar.gz", "windows-x86_64.zip")
ARCHIVE = re.compile(r"tessera-(v[0-9]+\.[0-9]+\.[0-9]+)-(" +
                     "|".join(re.escape(suffix) for suffix in SUFFIXES) + r")\Z")
SHA = re.compile(r"[0-9a-f]{40}\Z")
REPOSITORY = re.compile(r"[A-Za-z0-9_.-]+/[A-Za-z0-9_.-]+\Z")
CHECKSUM_LINE = re.compile(rb"([0-9a-f]{64})  ([A-Za-z0-9_.-]+)")


def digest(content):
    return hashlib.sha256(content).hexdigest()


def read_checksums(data):
    entries = {}
    for line in data.splitlines():
        match = CHECKSUM_LINE.fullmatch(line)
        if not match:
            raise ValueError("Invalid checksum line")
        checksum, name = (part.decode("ascii") for part in match.groups())
        if name in entries:
            raise ValueError(f"Duplicate checksum entry: {name}")
        entries[name] = checksum
    return entries


def load_artifacts(directory):
    files = {path.name: path for path in directory.iterdir()}
    if any(path.is_symlink() or not path.is_file() for path in files.values()):
        raise ValueError("Unexpected entry in the downloaded artifact directory")
    matches = [match for name in files if (match := ARCHIVE.fullmatch(name))]
    versions = {match[1] for match in matches}
    if len(versions) != 1 or len(matches) != len(SUFFIXES):
        raise ValueError("Expected three archives for one Tessera version")
    version = next(iter(versions))
    names = [f"tessera-{version}-{suffix}" for suffix in SUFFIXES]
    if set(files) != set(names) | {f"{name}.sha256" for name in names}:
        raise ValueError("Expected exactly the three platform archives and sidecars")

    payloads = {}
    checksums = {}
    for name in names:
        content = files[name].read_bytes()
        expected = read_checksums(files[f"{name}.sha256"].read_bytes())
        if not content or expected != {name: digest(content)}:
            raise ValueError(f"Missing, invalid or mismatched checksum for {name}")
        payloads[name] = content
        checksums[name] = expected[name]
    payloads["SHA256SUMS.txt"] = "".join(
        f"{checksum}  {name}\n" for name, checksum in checksums.items()
    ).encode("ascii")
    return payloads


class NoRedirect(HTTPRedirectHandler):
    def redirect_request(self, *args, **kwargs):
        return None


class GitHub:
    def __init__(self, repository, token):
        if not REPOSITORY.fullmatch(repository):
            raise ValueError("Invalid GitHub repository")
        self.repository = repository
        self.token = token
        self.opener = build_opener(NoRedirect())

    def call(self, endpoint, method="GET", data=None, *, content_type=None,
             host="api.github.com", allow_missing=False):
        if host not in ("api.github.com", "uploads.github.com"):
            raise ValueError("Invalid API hostname")
        headers = {
            "Authorization": f"Bearer {self.token}",
            "Accept": "application/vnd.github+json",
            "X-GitHub-Api-Version": "2022-11-28",
            "User-Agent": "Tessera-prerelease",
        }
        if content_type is None and data is not None:
            data = json.dumps(data).encode("utf-8")
            content_type = "application/json"
        if content_type:
            headers["Content-Type"] = content_type
        request = Request(f"https://{host}/repos/{self.repository}/{endpoint}",
                          method=method, data=data, headers=headers)
        try:
            with self.opener.open(request, timeout=60) as response:
                return json.load(response)
        except HTTPError as exc:
            if allow_missing and exc.code == 404:
                return None
            raise RuntimeError(f"GitHub API {method} {endpoint}: HTTP {exc.code}") from exc

    def find_release(self, tag):
        # The by-tag endpoint covers public releases; drafts need the list API.
        if found := self.call(f"releases/tags/{tag}", allow_missing=True):
            return found
        page = 1
        while True:
            releases = self.call(f"releases?per_page=100&page={page}")
            matches = [release for release in releases if release["tag_name"] == tag]
            if len(matches) > 1:
                raise RuntimeError(f"More than one release has tag {tag}")
            if matches:
                return matches[0]
            if len(releases) < 100:
                return None
            page += 1

    def tag(self, tag):
        return self.call(f"git/ref/tags/{tag}", allow_missing=True)

    def upload(self, release_id, name, content):
        return self.call(f"releases/{release_id}/assets?name={quote(name)}",
                         "POST", content, content_type="application/octet-stream",
                         host="uploads.github.com")

    def assets(self, release_id):
        # A release for this workflow has exactly four assets; one page is sufficient.
        return self.call(f"releases/{release_id}/assets?per_page=100")

    def manifest(self, asset_id):
        # gh follows the GitHub-supplied download URL without passing our token
        # through custom redirect handling. Only the small checksum file is read.
        return subprocess.run(
            ["gh", "api", "-H", "Accept: application/octet-stream",
             f"repos/{self.repository}/releases/assets/{int(asset_id)}"],
            check=True, stdout=subprocess.PIPE, timeout=60,
        ).stdout


def check_tag(api, tag, sha, required=False):
    ref = api.tag(tag)
    if ref is None and not required:
        return
    if (not ref or ref.get("object", {}).get("type") != "commit"
            or ref["object"].get("sha") != sha):
        raise RuntimeError(f"Tag {tag} does not point directly at the tested commit")


def by_name(assets):
    result = {asset["name"]: asset for asset in assets}
    if len(result) != len(assets):
        raise RuntimeError("The release contains duplicate asset names")
    return result


def check_asset(asset, checksum):
    if asset.get("state") != "uploaded" or asset.get("digest") != f"sha256:{checksum}":
        raise RuntimeError(f"Unexpected digest or upload state for {asset['name']}")


def verify_published(api, release_id, names):
    assets = by_name(api.assets(release_id))
    if set(assets) != names:
        raise RuntimeError("The existing prerelease does not have the expected assets")
    manifest = assets["SHA256SUMS.txt"]
    data = api.manifest(manifest["id"])
    check_asset(manifest, digest(data))
    checksums = read_checksums(data)
    if set(checksums) != names - {"SHA256SUMS.txt"}:
        raise RuntimeError("The existing prerelease has an incomplete manifest")
    for name, checksum in checksums.items():
        check_asset(assets[name], checksum)


def publish(api, sha, run_url, payloads):
    if not SHA.fullmatch(sha):
        raise ValueError("Expected a complete, lower-case commit SHA")
    tag = f"build-{sha}"
    check_tag(api, tag, sha)
    release = api.find_release(tag)
    if release is not None and not release.get("prerelease"):
        raise RuntimeError(f"Refusing to edit a non-prerelease for {tag}")
    if release is not None and not release.get("draft"):
        check_tag(api, tag, sha, required=True)
        verify_published(api, release["id"], set(payloads))
        print(f"Already published; leaving title, notes and assets untouched: {release['html_url']}")
        return
    if release is None:
        release = api.call("releases", "POST", {
            "tag_name": tag,
            "target_commitish": sha,
            "name": f"Tessera development build {sha[:12]}",
            "body": (f"Automated prerelease for commit `{sha}`.\n\n"
                     f"Verified [CI run]({run_url}). SHA-256 values are in `SHA256SUMS.txt`.\n\n"
                     "Development build; not a stable Tessera version."),
            "draft": True,
            "prerelease": True,
            "make_latest": "false",
        })
    if not release.get("draft") or release.get("target_commitish") != sha:
        raise RuntimeError(f"Refusing to publish an unexpected draft for {tag}")
    release_id = release["id"]
    assets = by_name(api.assets(release_id))
    if set(assets) - set(payloads):
        raise RuntimeError("Refusing to publish a draft with unexpected assets")
    for name, asset in assets.items():
        check_asset(asset, digest(payloads[name]))
    for name, data in payloads.items():
        if name not in assets:
            check_asset(api.upload(release_id, name, data), digest(data))
    current = by_name(api.assets(release_id))
    if set(current) != set(payloads):
        raise RuntimeError("Not all assets reached the draft")
    for name, asset in current.items():
        check_asset(asset, digest(payloads[name]))
    check_tag(api, tag, sha)
    # Do not send a name/body in the PATCH: maintainers may have edited the draft.
    result = api.call(f"releases/{release_id}", "PATCH", {
        "draft": False, "prerelease": True, "make_latest": "false",
    })
    if result.get("draft") or not result.get("prerelease"):
        raise RuntimeError("GitHub did not publish the prerelease as expected")
    check_tag(api, tag, sha, required=True)
    print(f"Published {result['html_url']}")


def main():
    directory = Path(sys.argv[1])
    api = GitHub(os.environ["GH_REPO"], os.environ["GH_TOKEN"])
    sha = os.environ["BUILD_SHA"]
    run_url = os.environ["CI_RUN_URL"]
    if not re.fullmatch(r"https://github\.com/" + re.escape(api.repository) +
                        r"/actions/runs/[0-9]+", run_url):
        raise ValueError("Invalid source CI run URL")
    publish(api, sha, run_url, load_artifacts(directory))


if __name__ == "__main__":
    main()
