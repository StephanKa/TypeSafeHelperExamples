# Changelog

Notable changes to this project are documented here.
Dated sections before the first release summarize notable Git history.

## Unreleased

### Added

- Header-only deadline, typed-flags, strong-value, state-machine, and hardware-concept libraries with Catch2 and package-consumer coverage.
- An opt-in architecture-spec assistant skill and CMake dependency checker.
- Commit-message traceability checking with a local hook and GitHub/GitLab CI gates.
- Project customizer support for host build options, ARM Cortex-M4 presets, and prune-mode removal of project requirements and traceability gates.

### Changed

- Commit and requirements guidance documents the enforced traceability policy and its approval boundaries.
- GitHub and GitLab CI build each optional example in its own matrix job. Compiler, static-analysis, and SBOM jobs disable examples to avoid Conan conflicts.

### Fixed

- GitHub sanitizer, coverage, and macOS jobs now build and test the same minimal preset they configure.

## v.2.0.0 - 2026-10-27

### Added

- Minimal examples-off CMake presets for Windows MSVC, Linux GCC 14/15, and Linux Clang 22.
- A compiled `myproject::core` library with an exported version API and installed-package consumer coverage.
- Pre-commit checks for CMake formatting, YAML/JSON, whitespace, and GitHub Actions; editor settings, CodeQL scanning, Dependabot coverage for vcpkg and Docker, and contribution templates.
- Opt-in vcpkg manifest-mode support with dedicated presets, feature mapping, ARM overlay triplet, CI coverage, and separate dependency guides; Conan remains the default.
- Opt-in experimental CMake SBOM generation for the installable `myproject::core` package, with CTest validation and a dedicated CI artifact.
- Optional CMake build and test instrumentation with trace files, compiler traces, and per-hook summary reports.
- `myproject::core` library, used by `intro` and both test frameworks instead of per-test copies of `factorial()`.
- Optional `magic_enum` example with a CTest smoke test.
- Optional `yaml-cpp` example with a CTest round-trip smoke test.
- Optional standalone Asio example with a CTest loopback smoke test.
- Optional Google Benchmark example comparing recursive and iterative factorial implementations.
- Optional ETL fixed-capacity vector example with host and ARM Cortex-M4 targets.
- Optional stdexec C++20 execution example fetched at a pinned 2026 upstream revision.
- Optional FlatBuffers schema-codegen and serialization example.
- Optional Cap'n Proto schema-codegen and message example.
- Optional Paho MQTT C++ client compile example.
- Optional gRPC greeter service/client with Protobuf 5.29.6 shared by cppzmq.
- Optional SDL3 software-surface example with a dummy-video CTest smoke test.
- Optional nanopb bounded-message example with host and ARM Cortex-M4 targets.
- Namespaced `myproject::project_options` and `myproject::project_warnings` alias targets.
- Install rules for `intro` and CPack archive packaging (ZIP on Windows, TGZ elsewhere).
- Installable `myproject::core` package with a classic CMake config and CMake 4.3+ CPS metadata, validated by downstream CTest consumers.
- A shared Dockerfile stage for the VS Code devcontainer, retaining its compiler and embedded-toolchain support.
- CI jobs for sanitizers (ASan, LSan, UBSan), GCC coverage with a gcovr report, and macOS with AppleClang.
- Dependabot updates for GitHub Actions.

### Changed

- Conan now pins Dear ImGui to 1.92.5 to match the requirement from `implot/0.17`; handwritten example headers use `.hpp` consistently.
- GitHub example-off jobs use minimal presets, and GitLab CI no longer exports the legacy Conan system-requirements variable.
- CMake files use four-space formatting; `AGENTS.md` documents minimal builds and the example maintenance checklist.
- Updated the AI-assistant bootstrap integration to upstream `v0.6`, including manifest v2, shared core guidance, and context-review/update workflows while preserving project-specific overlays.
- Conan example options now default to off, matching the CMake example options.
- Dependency feature options are declared before `project()` so Conan and vcpkg can provision only selected examples.
- The Conan package version is read from `project()` in `CMakeLists.txt`.
- CI and Docker use CMake 4.4.3 to exercise CPS package exports.
- Optional examples in `src/CMakeLists.txt` are enabled from a single `<dir>:<option>` list.
- Enabling `CPP_STARTER_USE_QT` builds only the Qt example, matching the Qt-only Conan dependency set.
- CI Linux jobs share a composite setup action, use a read-only token, cancel superseded PR runs, and build pushes only on `main`.
- CI installs LLVM from apt.llvm.org after verifying the signing-key fingerprint instead of running `llvm.sh` as root.
- Applied clang-format 22 to the C++ sources.
- `CMakePresets.json` now declares CMake 3.27 as its minimum, matching the schema version 7 preset fragments.
- `BUILD.md` and the dependency guides document per-feature CMake version requirements, customizer flags, package/SBOM and instrumentation checks, and Conan/vcpkg selection differences.

### Fixed

- Cross-compiling configurations no longer try to install the `myproject_core` package target, which is not created for ARM builds.
- Restored the missing `docopt.cpp` Conan requirement for `intro`.
- Resolved the Conan conflict between `fmt/12.2.0` and the `fmt/12.1.0` required by `spdlog/1.17.0`.
- MSVC builds now use the dynamic runtime that Conan packages are built with, fixing runtime-mismatch link errors.
- `factorial(0)` returns 1.
- Added the missing `<map>` include in `src/main.cpp`.

## v.1.0.0 - 2026-10-05

### Added

- Contributor and release instructions, including the changelog-before-tag workflow.
- A Linux/GCC quick-start build path in the README.
- CI coverage for project-customizer tests, Windows MSVC, and selected optional examples.
- Tests for customizer preset generation, dry runs, and pruning.

### Changed

- Shortened the README and linked detailed build guidance and CMake options to their canonical references.

### Fixed

- Pruning examples now also removes their CMake-to-Conan option mappings.

## 2026-10

### Changed

- Updated the assistant bootstrap guidance to upstream versions `v0.4` and `v0.5`.

## 2026-08

### Added

- Documented the Doxygen workflow and project-template customization.

### Changed

- Updated compiler presets for GCC 14-16 and Clang 18-22.
- Refreshed example library dependency versions.

## 2026-07

### Added

- Integrated project-specific AI agents, instructions, and skills from the `cpp-ai-assistants` bootstrap.

### Changed

- Adapted the GitLab workflow to the updated project setup.

## 2026-05

### Added

- Added a script to generate a project preset or prune unused examples and test frameworks.
- Added project-specific agent guidance.

### Changed

- Refined compiler warnings, sanitizer handling, CMake formatting, and CI setup.
- Added a Conan workaround for open62541 dependency generation.

## 2026-04

### Added

- Added Slint, Dear ImGui, and Qt example applications.

### Changed

- Split CMake presets into platform-specific files and reworked Conan integration.
- Updated the open62541 examples and clang-tidy integration.
