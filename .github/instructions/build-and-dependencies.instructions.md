---
description: "Use when configuring, building, testing, or changing dependency and preset workflows in this repository."
---

# Build & Dependencies

Apply this project profile together with [core build guidance](core-build-and-dependencies.instructions.md); exact commands remain in `BUILD.md`.

For exact commands, use [BUILD.md](../../BUILD.md). This file captures durable repository rules behind those commands.

## Source Of Truth

- `CMakePresets.json` is the entry point for preset discovery and includes the fragments under `cmake/presets/`.
- `conanfile.py` and `cmake/Conan.cmake` define Conan; `vcpkg.json`, `vcpkg-configuration.json`, and `cmake/Vcpkg.cmake` define vcpkg.

## Canonical Workflow

- Preset-based CMake configure is the canonical entry point.
- The repository uses the `cmake-conan` provider hook, so a normal `cmake --preset <preset>` configure is expected to provision dependencies automatically on the first relevant `find_package()` call.
- Presets ending in `-vcpkg` select vcpkg manifest mode and require `VCPKG_ROOT`; the manifest baseline pins the registry revision.
- Standalone `conan install` is optional and should only mirror the documented feature selection.
- Build and test preset names are derived from configure presets using `build-<preset>` and `test-<preset>`. Exceptions: `windows-clang-*` has no build preset; `*-static-analysis` and `gcc-arm-*` have no test preset.

## Dependency Policy

- Conan options, vcpkg features, and CMake cache variables must stay aligned when a feature can be toggled from either manager.
- Changes to `conanfile.py`, `cmake/Conan.cmake`, generated Conan preset files, or system-package installation behavior are high-impact.
- The post-processing workaround for Conan-generated `open62541` target files is intentional; do not remove or generalize it without validating on the affected CMake/Conan versions.

## Validation Expectations

- After touching presets, either manager's manifest/options, or build modules, validate with the nearest matching documented preset workflow rather than an ad-hoc compile.
- When changing static-analysis or sanitizer settings, validate on a compatible Clang or GCC preset and state any toolchain limitations explicitly.
- When changing cross-compilation logic, do not assume host-build validation is sufficient.

## Do Not Drift

- Do not add new package managers, preset naming schemes, or dependency bootstrap paths without explicit approval.
- Do not change default example-toggle behavior casually; it changes the effective dependency set and build surface.
