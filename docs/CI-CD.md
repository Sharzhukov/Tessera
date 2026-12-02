# CI and releases

Open a pull request against `main`. CI builds and runs CTest on Linux, macOS
and Windows, with an additional Linux ASan/UBSan job. `CI required` fails if
any matrix job fails. Each supported platform also builds and smoke-tests a release archive. Pull
requests upload the archives to their Actions run for inspection, without
publishing a release. CI also runs on pushes to main or manually from Actions.

The current tests include CLI startup and exit, not mathematical evaluation.
Add real lexer, parser, and evaluator cases as those features land.

## Protect main

Once Actions reports `CI required` on a PR, open **Settings → Rules → Rulesets**
and edit the existing **Protect main** ruleset. Keep pull requests, thread
resolution, linear history, and the restrictions on force pushes and deletion.
Add the `CI required` status check from GitHub Actions. For a solo maintainer,
keep required approvals at zero and turn off **Require approval of the most
recent reviewable push**. Revisit these two settings when a second maintainer
can review. Do not create a duplicate ruleset or select individual matrix jobs.

## Release

Update the version in the root `CMakeLists.txt` via a PR. After merging and
checking CI, tag a commit on `main` and push the tag. For example, if the
project version is `0.1.0` and you intend to publish that release:

```bash
git switch main
git pull --ff-only
git tag -a v0.1.0 -m "Tessera v0.1.0"
git push origin refs/tags/v0.1.0
```

The stable tag must match the CMake version. The release workflow repeats CI,
checks that each packaged CLI starts, then creates a GitHub Release with
Linux x86_64, macOS Universal, and Windows x64 archives and SHA-256 checksums.
This uses GitHub's built-in token. It does not publish to stores or sign/notarize
binaries. A successfully built release is not proof that the parser is complete.
