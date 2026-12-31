# Build Instructions

This file documents the canonical configure, build, test, and analysis workflow for `TypeSafeHelperExamples`.

## Directory Layout

All paths below are relative to the repository root.

| Directory / file | Purpose |
|---|---|
| `out/build/<preset>/` | Canonical build directory for CMake presets |
| `out/install/<preset>/` | Canonical install tree for CMake presets |
| `out/build/<preset>/compile_commands.json` | Compilation database for Ninja-based presets |
| `out/build/<preset>/src/core/generated/include/myproject/version.hpp` | Generated public version header configured from `templates/version.hpp.in` |
| `ConanPresets.json` | Conan-generated preset integration file |
| `vcpkg.json` | vcpkg manifest, feature definitions, baseline, and package overrides |
| `vcpkg-configuration.json` | vcpkg overlay-triplet configuration |
| `out/vcpkg_installed/<preset>/` | vcpkg manifest installation root for a preset |
| `cmake-build-*` | IDE-local build trees; not the canonical shared workflow |

## Prerequisites

- CMake 4.0.0 or newer
  - CPS package metadata and `ENABLE_SBOM` require CMake 4.3 or newer; `ENABLE_CMAKE_INSTRUMENTATION` requires CMake 4.4 or newer
  - The Conan recipe requests CMake 4.3 or newer as a tool requirement when Conan builds packages
- Conan 2.x for default presets, or a vcpkg checkout with `VCPKG_ROOT` set for `*-vcpkg` presets
- Python 3 for helper scripts invoked by CMake targets
- A compiler toolchain that matches the selected preset
  - Linux/macOS host builds: GCC 14-16 or Clang 18-22
  - Windows host builds: Visual Studio 2019/2022, `clang-cl`, or MinGW depending on preset
- Optional tools when using the corresponding validation surface
  - `clang-format`
  - `pre-commit` for the configured format and repository checks
  - `clang-tidy`
  - `cppcheck`
  - `include-what-you-use`
  - Doxygen and Graphviz
  - Docker for the devcontainer workflow

## Configure Dependencies

Choose a dependency manager through the configure preset. Existing presets use Conan. Presets ending in `-vcpkg` use the checked-in manifest and require `VCPKG_ROOT` to reference the vcpkg checkout at the pinned baseline.

For package-manager details, see the [dependency overview](docs/dependencies/README.md), [Conan guide](docs/dependencies/conan.md), and [vcpkg guide](docs/dependencies/vcpkg.md). These cover manager selection, features, installation, and triplets.

Example selection uses the same `CPP_STARTER_USE_*` cache variables with both managers. The example and test-framework declarations live in `cmake/ExampleOptions.cmake`.

### Customize The Example Selection

`scripts/customize-project.py` selects which examples and test frameworks to keep. Without arguments it prompts interactively.

```powershell
python scripts/customize-project.py --list
python scripts/customize-project.py --examples slint --test-framework catch2
python scripts/customize-project.py --examples slint --test-framework catch2 --build-options coverage asan --embedded
python scripts/customize-project.py --examples slint --test-framework catch2 --mode prune --dry-run
python scripts/customize-project.py --mode prune --delete-requirements --dry-run
```

| Flag | Meaning |
|---|---|
| `--list` | Print the valid example keys and exit |
| `--examples KEY ...` | Examples to keep; the available key is `slint` |
| `--test-framework` | `catch2` |
| `--mode configure` | Default. Overwrites `CMakeUserPresets.json` with `custom-selection` (Conan) and `custom-selection-vcpkg` presets and prints equivalent commands |

Configure and prune options:

| Flag | Meaning |
|---|---|
| `--build-options [OPTION ...]` | Host-only CMake build features: `coverage`, `asan`, `lsan`, `ubsan`, `tsan`, `msan`, `cppcheck`, `clang_tidy`, `iwyu`, `doxygen`, `pch`, `ipo`, `time_trace`, `instrumentation`, or `sbom`. Omitted options are OFF |
| `--embedded` | Add ARM Cortex-M4 debug/release configure and build presets for Conan and vcpkg; disable host examples and test frameworks |
| `--mode prune` | Destructive. Deletes unused source/test directories and updates CMake, Conan, and vcpkg selections; asks for confirmation |
| `--delete-requirements` | In prune mode only, remove project requirements and traceability files and references listed below |
| `--dry-run` | Show the changes without writing files |

Configure mode still generates `custom-selection` and `custom-selection-vcpkg` presets for the selected examples and test frameworks. All unselected host build options are written as OFF.

Check compiler and tool compatibility before enabling analysis or sanitizers. SBOM support requires CMake 4.3 or newer. Instrumentation requires CMake 4.4 or newer and a Ninja or Makefiles generator.

The script rejects thread-sanitizer combinations with address, leak, or memory sanitizers. It also rejects memory-sanitizer combinations with address, leak, or thread sanitizers.

ARM presets disable test frameworks and host examples. Host build options do not carry to ARM presets.

Prune mode with `--delete-requirements` deletes `docs/requirements.md`, `docs/change-requests.md`, `.githooks/traceability.json`, `.github/workflows/commit-traceability.yml`, and the GitLab traceability job. It removes current-project references in `CONTRIBUTING.md`, `CHANGELOG.md`, `docs/README.md`, and `docs/ai-assistants-migration.md`. Generic traceability tools and examples remain available. Adjust external branch-protection checks manually.

This option is destructive and is valid only with `--mode prune`; `--dry-run` previews its file changes. Actual prune operations require typing `yes` at the confirmation prompt. The host `custom-selection` presets inherit `conf-common`; choose a compiler with `-DCMAKE_CXX_COMPILER=<compiler>`. Commit or stash work before using `--mode prune`.

## Configure

List presets:

```powershell
cmake --list-presets
```

Common configure commands:

```powershell
# Linux/macOS host build
cmake --preset unixlike-gcc-14-debug

# Linux/macOS static-analysis host build
cmake --preset unixlike-clang-19-debug-static-analysis

# Windows MSVC host build
cmake --preset windows-2022-msvc-debug

# Windows MSVC host build with optional examples disabled
cmake --preset windows-2022-msvc-debug-minimal

# Linux GCC 15 host build with optional examples disabled
cmake --preset unixlike-gcc-15-debug-minimal

# Linux GCC 14 host build with optional examples disabled
cmake --preset unixlike-gcc-14-debug-minimal

# Linux Clang 22 host build with optional examples disabled
cmake --preset unixlike-clang-22-debug-minimal

# Windows MSVC host build with vcpkg
cmake --preset windows-2022-msvc-debug-vcpkg

# Linux GCC 15 host build with vcpkg
cmake --preset unixlike-gcc-15-debug-vcpkg

# Windows clang-cl host build
cmake --preset windows-clang-debug

# ARM cross-compiling example
cmake --preset gcc-arm-debug

# ARM cross-compiling example with vcpkg
cmake --preset gcc-arm-debug-vcpkg
```

Preset-based configure writes build output to `out/build/<preset>/` and install output to `out/install/<preset>/`.

## Build

Build the matching build preset for the configure preset you selected.

```powershell
cmake --build --preset build-unixlike-gcc-14-debug
cmake --build --preset build-unixlike-clang-19-debug-static-analysis
cmake --build --preset build-windows-2022-msvc-debug
cmake --build --preset build-windows-2022-msvc-debug-minimal
cmake --build --preset build-unixlike-gcc-15-debug-minimal
cmake --build --preset build-unixlike-gcc-14-debug-minimal
cmake --build --preset build-unixlike-clang-22-debug-minimal
cmake --build --preset build-gcc-arm-debug
```

The `windows-clang-*` configure presets have no matching build preset; build them from the build directory:

```powershell
cmake --build out/build/windows-clang-debug
```

## Run Tests

### Unit tests and CTest host validation

```powershell
ctest --preset test-unixlike-gcc-14-debug
ctest --preset test-unixlike-clang-19-debug
ctest --preset test-windows-2022-msvc-debug
ctest --preset test-windows-2022-msvc-debug-minimal
ctest --preset test-unixlike-gcc-15-debug-minimal
ctest --preset test-unixlike-gcc-14-debug-minimal
ctest --preset test-unixlike-clang-22-debug-minimal
```

The `*-static-analysis` presets have no test preset; they are build-only.

Besides the Catch2 suite, CTest runs:

- `example.<name>` smoke tests registered by enabled examples in their own `src/<example>/CMakeLists.txt`
- `package_install`, which installs the build into `out/build/<preset>/package-test-prefix/`
- `package_consumer_classic_*`, which configures and builds `test/package_consumer` against the classic CMake config
- `package_consumer_cps_*` on CMake 4.3 or newer, which checks that the CPS file is selected
- `package_sbom` when `ENABLE_SBOM=ON`, which checks that the build-tree and installed SBOMs contain a non-empty JSON-LD `@graph` (not full SPDX schema validation)

### Cross-compiling presets

Cross-compiling presets under `gcc-arm-*` do not build or run the normal test suites locally, have no test preset, and do not install the `myproject::core` package.

## GitLab Conan Registry Validation

The native GitLab Conan registry integration is gated until administrator compatibility checks pass and real CI/CD credentials replace the placeholders. See the [Conan guide](docs/dependencies/conan.md#gitlab-ci-binary-registry) for prerequisites, permissions, and migration.

Run the helper and existing customizer regression tests locally:

```powershell
python -m unittest discover -s scripts -p "test_*.py"
```

Use the target GitLab instance's CI lint to validate the merged/expanded `.gitlab-ci.yml`, including inherited caches, matrix entries, and protected/read-only contexts. Local YAML parsing does not replace GitLab CI lint.

After compatibility verification, run these steps in a disposable project's Linux GitLab job with the normal CI variables, Conan 2.31.2 on `PATH`, and `$EXAMPLES_OFF` from `.gitlab-ci.yml`:

```sh
python3 scripts/gitlab_conan_registry.py validate
python3 scripts/gitlab_conan_registry.py setup
cmake --preset unixlike-gcc-14-debug -DCXX_STANDARD=20 $EXAMPLES_OFF
python3 scripts/gitlab_conan_registry.py publish
cmake --build --preset build-unixlike-gcc-14-debug
ctest --preset test-unixlike-gcc-14-debug
conan list "*#*:*#*" --format=json --out-file=local-packages.json
conan list "*#*:*#*" --remote=gitlab --format=json --out-file=registry-packages.json
```

Run `setup` once to populate the registry. In a new job, test an empty-home warm download; do not run `setup` twice in one home. Compare recipe revisions, package IDs, and package revisions for the local dependency closure against the registry listing. The second run must use matching GitLab binaries without missing-binary source builds for an unchanged graph. Do not publish credential-bearing Conan configuration as an artifact.

Repeat with representative compiled examples and build tools, then the existing full matrix, preserving build-only ARM/static-analysis behavior. Also verify invalid/missing credentials, read-only upload denial, server outages, and concurrent/repeated publication. These service checks require real GitLab access and cannot be established by the local mocked tests.

## Static Analysis And Formatting

Use a static-analysis preset when you want the compiler-integrated checks enabled:

```powershell
cmake --preset unixlike-clang-19-debug-static-analysis
cmake --build --preset build-unixlike-clang-19-debug-static-analysis
```

Run the repository formatting and configuration checks with pre-commit:

```powershell
pre-commit run --all-files
```

CI also runs these pre-commit checks on all tracked files. Its static-analysis job uses clang-tidy 22.

Run formatting and clang-tidy helper targets from the configured build directory:

```powershell
cmake --build out/build/unixlike-clang-19-debug-static-analysis --target clang-format-check
cmake --build out/build/unixlike-clang-19-debug-static-analysis --target clang-format-fix
cmake --build out/build/unixlike-clang-19-debug-static-analysis --target clang-tidy-check
cmake --build out/build/unixlike-clang-19-debug-static-analysis --target clang-tidy-diff-check
```

`cppcheck` runs as part of the configured build only when `ENABLE_CPPCHECK=ON`. There is no standalone `cppcheck` build target in this repository.

## Doxygen

Configure a host preset with Doxygen enabled, then build the generated documentation target:

```powershell
cmake --preset unixlike-gcc-14-debug -DENABLE_DOXYGEN=ON
cmake --build --preset build-unixlike-gcc-14-debug --target doxygen-docs
```

Open the generated API documentation at `out/build/unixlike-gcc-14-debug/docs/doxygen/html/index.html`.

## Coverage And Sanitizers

Use the ad-hoc cache variables below for sanitizer validation on a normal host preset.

For ad-hoc host builds, add the relevant cache variables to a normal preset:

```powershell
cmake --preset unixlike-clang-19-debug -DENABLE_SANITIZER_ADDRESS=ON -DENABLE_SANITIZER_LEAK=ON -DENABLE_SANITIZER_UNDEFINED_BEHAVIOR=ON
cmake --build --preset build-unixlike-clang-19-debug
ctest --preset test-unixlike-clang-19-debug
```

Coverage support is available through `ENABLE_COVERAGE=ON` on compatible GCC/Clang builds.

## Build Instrumentation

CMake 4.4 or newer can collect build and test timing data with `ENABLE_CMAKE_INSTRUMENTATION=ON`. The option supports Ninja and Makefiles generators. It enables a Google Trace Event timeline, static and dynamic host information, and a summary callback. With Clang and `ENABLE_BUILD_WITH_TIME_TRACE=ON`, compiler trace files are collected too.

Use the Clang 22 Ninja instrumentation preset; compiler caching is disabled so cache hits do not hide compile timings:

```powershell
cmake --preset unixlike-clang-22-debug-instrumented
cmake --build --preset build-unixlike-clang-22-debug-instrumented
ctest --preset test-unixlike-clang-22-debug-instrumented
```

The summary callback runs on the `postBuild`, `postCMakeBuild`, and `postCTest` hooks. For each hook it writes `out/build/unixlike-clang-22-debug-instrumented/instrumentation/<hook>/` containing:

- `summary.md` with build metadata, command wall times, the ten slowest commands, compile time per target, and host information
- a copy of the Google Trace Event JSON timeline
- `compile-traces/` with up to ten of the slowest Clang `-ftime-trace` files

The callback also prints the five slowest commands to the console. Open the copied Google Trace Event JSON file in [Perfetto](https://ui.perfetto.dev/) to inspect the build timeline. CMake keeps its source instrumentation data under `.cmake/instrumentation/` only until callbacks finish; the callback copies artifacts to the persistent report directory.

## IDE Notes

- VS Code CMake Tools and Visual Studio should use the repository presets instead of ad-hoc configure commands.
- Ninja-based presets write `compile_commands.json` into `out/build/<preset>/`.
- The generated version header lives under `out/build/<preset>/src/core/generated/include/myproject/version.hpp`.
- `cmake-build-*` directories are IDE-local and should not be treated as the canonical documented workflow.

## Troubleshooting

- **Unexpected CMake version on Windows:** STM32CubeCLT can put CMake 3.28 earlier on `PATH`. CMake 3.28 is below the repository minimum; check `Get-Command cmake` and use CMake 4.0.0 or newer, or the CMake 4.4.3 installed by CI and the devcontainer.
- **ARM cross-compilation:** the GNU toolchain preset expects `/opt/arm-gnu-toolchain-16.2.rel1-x86_64-arm-none-eabi`; use the documented Linux container or CI setup when that path is unavailable on the host.
- **Conan imgui conflict:** `implot/0.17` requires `imgui/1.92.5`; keep the direct imgui requirement in `conanfile.py` aligned with it.

## Packaging Or Release Artifacts

Install the `myproject::core` development package into the preset's install tree, or create an archive (ZIP on Windows, TGZ elsewhere) with CPack:

```powershell
cmake --install out/build/windows-2022-msvc-debug --config Debug
cpack --config out/build/windows-2022-msvc-debug/CPackConfig.cmake -C Debug -B out/package
```

The install output for a preset goes to `out/install/<preset>/`. Optional examples are not installed, and cross-compiling presets do not install the core package. The core package installs its public headers and classic CMake config under `lib/cmake/myproject`. CMake 4.3 or newer also installs `myproject.cps` in its platform-specific CPS search directory. On Windows, that directory is `cps/myproject`. Consumers can use `find_package(myproject CONFIG REQUIRED)` and link `myproject::core`.

CTest validates installation and downstream consumption of the classic config. On CMake 4.3 or newer, it also checks that the default `find_package(myproject)` lookup selects the CPS file.

### Experimental SBOM

The opt-in `ENABLE_SBOM` option generates an SPDX 3.0.1 JSON-LD SBOM for the `myprojectTargets` export set, which currently contains `myproject::core`. It does not include optional examples. SBOM support requires CMake 4.3 or newer and remains experimental in CMake 4.3 and 4.4.

Use the Clang 22 SBOM preset to configure, build, test, and install:

```powershell
cmake --preset unixlike-clang-22-debug-sbom
cmake --build --preset build-unixlike-clang-22-debug-sbom
ctest --preset test-unixlike-clang-22-debug-sbom
cmake --install out/build/unixlike-clang-22-debug-sbom --prefix out/install/unixlike-clang-22-debug-sbom
```

The build-tree SBOM is written to `out/build/unixlike-clang-22-debug-sbom/sbom/myproject/myproject.spdx.json`. Installation writes `out/install/unixlike-clang-22-debug-sbom/share/sbom/myproject.spdx.json`.

The project selects the experimental feature UUID for CMake 4.3 and 4.4 when `CMAKE_EXPERIMENTAL_GENERATE_SBOM` is not already set. For other CMake versions, pass the UUID documented in that version's `Help/dev/experimental.rst` with `-DCMAKE_EXPERIMENTAL_GENERATE_SBOM=<uuid>`. See [Kitware's SBOM overview](https://www.kitware.com/generating-sboms-with-cmake/) for feature background.

CMake 4.4.4 emits the command-level `LICENSE` value as SPDX `dataLicense`, but does not yet serialize the core target's `SPDX_LICENSE` property into the SBOM.

## Project-Specific Profile

This repository imports the core C++ bootstrap plus the `cpp-example-project` profile overlay, mapped into `.github/instructions/`. Project-specific assistant skills are available under `.github/skills/`; the project overview and role guides are recorded in `AGENTS.md` and `.ai/agents/`.
