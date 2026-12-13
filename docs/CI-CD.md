# CI and releases

[CI](../.github/workflows/ci.yml) builds and runs CTest on Linux, macOS, and Windows for pull requests and
pushes to `main`. It can also be started manually in GitHub Actions. Linux has
additional ASan/UBSan coverage. The aggregate `CI required` check fails if
any platform or repository hygiene check fails.

Open the workflow run's **Artifacts** section to download the platform archive
and its SHA-256 checksum. The build reopens each archive and starts the extracted
executable, and verifies that a separate CMake project can find and use the
installed `Tessera::Core` target. These checks do not by themselves publish a
release or assert that the math evaluator already exists.

The test matrix builds the Debug presets, including the optional FTXUI
executable. The current tests cover:

- CLI startup, EOF, blank input, and stopping at `exit`.
- TUI startup with `--help`. It checks that the banner appears, not
  interactive rendering or calculation.
- Legacy context variables and constants.

The packaged release build disables legacy and builds the plain `tessera`
CLI. **The archives do not include `tessera_tui` or the SDK.** The installed
SDK smoke test is a separate CI step. To build the TUI locally, follow the
[quick start](CMake-Short%20Build.md).

The hygiene check rejects files already tracked despite matching `.gitignore`,
including local `.codex/` folders and build output. Ignoring a file does not
remove it from Git's index or history.

## Protect main

Once Actions reports `CI required` on a PR, open **Settings → Rules → Rulesets**
and edit the existing **Protect main** ruleset. Keep pull requests, thread
resolution, linear history, and the restrictions on force pushes and deletion.
Add the `CI required` status check from GitHub Actions. For a solo maintainer,
keep required approvals at zero and turn off **Require approval of the most
recent reviewable push**. Revisit these two settings when a second maintainer
can review. Do not create a duplicate ruleset or select individual matrix jobs.

## Automatic prereleases from main

A successful CI run triggered by a push to `main` qualifies for publication
by the separate [Prerelease](../.github/workflows/prerelease.yml) workflow.
That includes documentation-only pushes to `main` because CI has no path filter. It publishes one editable GitHub prerelease with the
tag `build-<full-commit-SHA>` pointing to the tested commit. There is no manual
tag step for prereleases, and they are never marked **Latest**. Pull requests,
manual CI runs and stable tag builds do not trigger this workflow.

The publisher uses the archives and SHA-256 sidecars from that exact CI run.
It verifies all three archives, uploads them and `SHA256SUMS.txt` to a draft,
then verifies GitHub's uploaded asset digests before making it public. A retry
will reuse matching draft assets; it will never overwrite a release, its title
or notes, or its assets. If an earlier draft contains mismatched files, inspect
the draft instead of expecting an automatic replacement. Archive names retain
the CMake project version; the GitHub prerelease tag identifies the exact build.

These are unsigned development snapshots, not finished stable releases.

## Stable release by version tag

Update the version in the root `CMakeLists.txt` via a PR. After merging and
checking CI, tag a commit on `main` and push the tag. For example, if the
project version is `0.1.0` and you intend to publish that release:

```bash
git switch main
git pull --ff-only
git tag -a v0.1.0 -m "Tessera v0.1.0"
git push origin refs/tags/v0.1.0
```

The stable tag must match the CMake version, and its commit must be in
`main` history. The [release workflow](../.github/workflows/release.yml) repeats CI,
checks that each packaged CLI starts, then creates a GitHub Release with
Linux x86_64, macOS Universal, and Windows x64 CLI archives and
`SHA256SUMS.txt`.
This uses GitHub's built-in token. It does not publish to stores or sign/notarize
binaries. A successfully built release is not proof that the parser is complete.
