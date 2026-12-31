# Contributing

Thanks for contributing to `TypeSafeHelperExamples`.

## Development Workflow

1. Create a focused branch for your change.
2. Update the relevant code, tests, and documentation. Add user-visible changes to the `Unreleased` section of [CHANGELOG.md](CHANGELOG.md).
3. Configure, build, and test using the commands in [BUILD.md](BUILD.md). Run the checks relevant to the files you changed.
4. Open a pull request describing the motivation, changes, and validation performed.

Keep changes focused and follow the conventions in the surrounding code. Changes to example selection should keep `cmake/ExampleOptions.cmake`, `src/CMakeLists.txt`, `test/CMakeLists.txt`, `conanfile.py`, `vcpkg.json`, and `scripts/customize-project.py` aligned.

Optional: install the [pre-commit](https://pre-commit.com/) hooks to run clang-format and the customizer tests on every commit:

```bash
python -m pip install pre-commit
pre-commit install
```

## Commit Traceability

The local commit hook and GitHub Actions/GitLab CI jobs enforce Conventional
Commit messages and requirement trailers. Follow the [commit traceability
policy](.githooks/README.md): implementation and mixed commits must reference
applicable `Approved` requirements in [docs/requirements.md](docs/requirements.md).
Requirement-only commits may reference `Proposed`, `Approved`, or `Deprecated`
requirements. Do not approve requirements solely to make a commit pass.

This checkout has `core.hooksPath` set to `.githooks`. Configure the same
repository-local setting in other clones to activate the hook:

```powershell
git config --local core.hooksPath .githooks
```

The approved `ENG-TRACE-001` maintenance record in
[docs/change-requests.md](docs/change-requests.md) is intended only for the
initial gate-adoption commit. The checker validates its approval and category,
not whether the exception is relevant or used only once; reviewers must reject
its reuse. Keep GitHub and GitLab branch-protection settings configured to
require the traceability status checks; workflow files alone do not make those
external checks required.

## Release Workflow

Use semantic version components: increment the major number for incompatible changes, the minor number for backward-compatible features, and the patch number for fixes. Release tags use the format `v.MAJOR.MINOR.PATCH`, for example `v.1.2.3`.

1. Run the required build and test checks from [BUILD.md](BUILD.md).
2. Update [CHANGELOG.md](CHANGELOG.md): move the relevant `Unreleased` entries under a version-and-date heading, then leave an empty `Unreleased` section at the top.
3. Commit the changelog update before creating the tag. Use a message such as `docs(changelog): release v.1.2.3`.
4. Create an annotated tag on that commit:

   ```bash
   git tag -a v.1.2.3 -m "Release v.1.2.3"
   ```

5. Verify the tag points to the release commit, then push the commit and tag to the project's chosen remote:

   ```bash
   git show --no-patch --decorate v.1.2.3
   git push <remote> <branch>
   git push <remote> v.1.2.3
   ```
