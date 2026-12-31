---
description: "Use when changing CMake target structure, example composition, generated files, or cross-compilation architecture in this repository."
---

# Architecture

Apply this project profile together with [core architecture guidance](core-architecture.instructions.md); this file records repository-specific structure and target-wiring rules.

This repository is a starter template plus a collection of optional example sub-projects. Its architecture is driven more by build composition and tooling surfaces than by a single runtime domain model.

## Repository Shape

- `CMakeLists.txt` is the root entry point and wires common configuration once.
- `cmake/` contains reusable modules for warnings, sanitizers, analyzers, presets, caching, docs, and cross-compilation.
- `src/` contains the compiled `myproject_core` package target (`src/core/`) and optional examples guarded by CMake options.
- `test/` contains Catch2 and GoogleTest suites plus the package consumer and SBOM checks.
- `templates/` contains configure-time templates such as the generated version header source.
- `scripts/` contains helper tooling that must remain consistent with the build option graph.
- `docker/` and `.devcontainer/` provide reproducible onboarding environments.

## Target Wiring Pattern

- Shared compile features, warnings, and sanitizer-related settings are propagated through the `project_options` and `project_warnings` `INTERFACE` targets. Link them through their `myproject::` aliases so a typo fails at configure time.
- Optional examples and test frameworks are declared in `cmake/ExampleOptions.cmake` before `project()`; examples are wired in `src/CMakeLists.txt` and test frameworks in `test/CMakeLists.txt`.
- `cmake/Packaging.cmake` installs and exports `myproject::core` (classic config, CPS, optional SBOM) for host builds only; cross builds do not create `myproject_core`.
- Test surfaces are enabled separately from production/example targets and are skipped entirely for cross-compiling configurations.
- Conan options, vcpkg manifest features, and CMake feature toggles must stay aligned for optional integrations.

## Architectural Constraints

- Build tooling is part of the product experience in this repository. Changes to presets, analyzers, sanitizers, caching, or container setup are high-impact.
- Generated files under active build directories are outputs. Edit `templates/version.hpp.in` or the CMake configuration logic instead.
- `scripts/customize-project.py` is coupled to the example-toggle structure. When example directories, option names, or dependency-manager features change, update the script in the same change.
- Cross-compilation support under `cmake/arm-cortex-gnu/` and `src/embedded/` intentionally diverges from host builds and must be treated as its own path.

## Adding An Example

When adding or removing an optional example, update and validate the connected surfaces together:

1. Declare its `CPP_STARTER_USE_*` option in `cmake/ExampleOptions.cmake`.
2. Add its source directory and option mapping in `src/CMakeLists.txt`; add its target and CTest smoke test in the example's `CMakeLists.txt` where applicable.
3. Align Conan option wiring in `cmake/Conan.cmake` and `conanfile.py`, and vcpkg feature/dependency wiring in `cmake/Vcpkg.cmake` and `vcpkg.json`.
4. Update the example registry and prune behavior in `scripts/customize-project.py`, plus the temporary-repository fixture and assertions in `scripts/test_customize_project.py`.
5. Update the examples-off preset in `cmake/presets/base.json`, CI selections, and the example list in `README.md`.
6. Run `python -m unittest discover -s scripts -p "test_*.py"`, then configure, build, and test the relevant host or cross preset.

## Architecture Change Rules

- Require explicit review for changes to `cmake/Options.cmake`, `cmake/ExampleOptions.cmake`, dependency-provider modules, `vcpkg.json`, `src/CMakeLists.txt`, `test/CMakeLists.txt`, `conanfile.py`, preset files, toolchain files, or generated-file templates.
- Do not introduce new dependency acquisition paths, generator layers, or code-generation steps without approval.
- Keep example-toggle wiring coherent across CMake options, Conan options, vcpkg features, source subdirectories, documentation, and `scripts/customize-project.py`.
