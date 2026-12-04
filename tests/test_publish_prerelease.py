import copy
from pathlib import Path
import tempfile
import unittest

from scripts import publish_prerelease as app


SHA = "1" * 40
NAME = f"build-{SHA}"
URL = "https://github.com/owner/Tessera/actions/runs/42"
ARCHIVES = [f"tessera-v0.1.0-{suffix}" for suffix in app.SUFFIXES]


def create_artifacts(directory):
    for name in ARCHIVES:
        content = name.encode("ascii")
        (directory / name).write_bytes(content)
        (directory / (name + ".sha256")).write_text(
            f"{app.digest(content)}  {name}\n", encoding="ascii"
        )


class FakeGitHub:
    def __init__(self):
        self.release = None
        self.ref = None
        self.uploaded = {}
        self.writes = []

    def tag(self, tag):
        if tag != NAME:
            raise AssertionError(tag)
        return copy.deepcopy(self.ref)

    def find_release(self, tag):
        if tag != NAME:
            raise AssertionError(tag)
        return copy.deepcopy(self.release)

    def call(self, endpoint, method, data):
        self.writes.append((endpoint, method, copy.deepcopy(data)))
        if endpoint == "releases" and method == "POST":
            self.release = {"id": 1, "html_url": f"https://github.com/owner/Tessera/releases/tag/{NAME}",
                            **data}
        elif endpoint == "releases/1" and method == "PATCH":
            assert len(self.uploaded) == 4 and len(self.assets(1)) == 4
            self.release.update(data)
            self.ref = {"object": {"type": "commit", "sha": SHA}}
        else:
            raise AssertionError((endpoint, method))
        return copy.deepcopy(self.release)

    def upload(self, release_id, name, content):
        assert release_id == 1 and self.release["draft"] and name not in self.uploaded
        self.writes.append(("upload", name))
        asset = {"id": len(self.uploaded) + 1, "name": name, "state": "uploaded",
                 "digest": f"sha256:{app.digest(content)}"}
        self.uploaded[name] = (asset, content)
        return copy.deepcopy(asset)

    def assets(self, release_id):
        assert release_id == 1
        return [copy.deepcopy(asset) for asset, _ in self.uploaded.values()]

    def manifest(self, asset_id):
        asset, content = self.uploaded["SHA256SUMS.txt"]
        assert asset_id == asset["id"]
        return content


class PublisherTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.directory = Path(temp.name)
        create_artifacts(self.directory)
        self.payloads = app.load_artifacts(self.directory)
        self.api = FakeGitHub()

    def test_all_assets_are_uploaded_to_a_draft_before_publishing(self):
        app.publish(self.api, SHA, URL, self.payloads)
        first = self.api.writes[0]
        self.assertEqual(first[:2], ("releases", "POST"))
        self.assertTrue(first[2]["draft"])
        self.assertTrue(first[2]["prerelease"])
        self.assertEqual(first[2]["target_commitish"], SHA)
        self.assertEqual(first[2]["make_latest"], "false")
        self.assertEqual([x[0] for x in self.api.writes[1:5]], ["upload"] * 4)
        self.assertEqual(self.api.writes[-1], (
            "releases/1", "PATCH", {"draft": False, "prerelease": True, "make_latest": "false"}
        ))

    def test_rerun_does_not_replace_published_assets_or_edited_text(self):
        app.publish(self.api, SHA, URL, self.payloads)
        self.api.release.update(name="Manually edited", body="Keep this note")
        self.api.writes.clear()
        rebuilt = dict(self.payloads)
        rebuilt[ARCHIVES[0]] = b"new timestamp in archive"
        app.publish(self.api, SHA, URL, rebuilt)
        self.assertFalse(self.api.writes)
        self.assertEqual(self.api.release["name"], "Manually edited")
        self.assertEqual(self.api.release["body"], "Keep this note")

    def test_rerun_resumes_a_draft_and_preserves_edited_notes(self):
        self.api.call("releases", "POST", {"tag_name": NAME, "target_commitish": SHA,
                                         "draft": True, "prerelease": True,
                                         "name": "Custom title", "body": "Custom notes"})
        first = ARCHIVES[0]
        self.api.upload(1, first, self.payloads[first])
        self.api.writes.clear()
        app.publish(self.api, SHA, URL, self.payloads)
        self.assertNotIn(("upload", first), self.api.writes)
        self.assertEqual(self.api.release["name"], "Custom title")
        self.assertEqual(self.api.release["body"], "Custom notes")

    def test_bad_draft_asset_is_not_overwritten_or_published(self):
        self.api.call("releases", "POST", {"tag_name": NAME, "target_commitish": SHA,
                                         "draft": True, "prerelease": True})
        self.api.upload(1, ARCHIVES[0], b"wrong")
        self.api.writes.clear()
        with self.assertRaises(RuntimeError):
            app.publish(self.api, SHA, URL, self.payloads)
        self.assertFalse(self.api.writes)
        self.assertTrue(self.api.release["draft"])

    def test_tag_pointing_at_different_commit_is_rejected(self):
        self.api.ref = {"object": {"type": "commit", "sha": "2" * 40}}
        with self.assertRaises(RuntimeError):
            app.publish(self.api, SHA, URL, self.payloads)
        self.assertFalse(self.api.writes)

    def test_corrupted_archive_is_rejected(self):
        (self.directory / ARCHIVES[0]).write_bytes(b"corrupted")
        with self.assertRaises(ValueError):
            app.load_artifacts(self.directory)

    def test_unexpected_and_missing_files_are_rejected(self):
        (self.directory / "extra.bin").touch()
        with self.assertRaises(ValueError):
            app.load_artifacts(self.directory)
        (self.directory / "extra.bin").unlink()
        (self.directory / ARCHIVES[0]).unlink()
        with self.assertRaises(ValueError):
            app.load_artifacts(self.directory)

    def test_checksum_sidecar_cannot_reference_other_paths(self):
        path = self.directory / f"{ARCHIVES[0]}.sha256"
        path.write_text(f"{'1' * 64}  ../secret\n", encoding="ascii")
        with self.assertRaises(ValueError):
            app.load_artifacts(self.directory)


if __name__ == "__main__":
    unittest.main()
