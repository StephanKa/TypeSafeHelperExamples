# Dependency Managers

Conan remains the default dependency manager. Existing presets use the `cmake-conan` provider. vcpkg is an opt-in alternative selected by dedicated presets ending in `-vcpkg`; these use manifest mode and require `VCPKG_ROOT`.

Both managers consume the same `CPP_STARTER_USE_*` CMake options, declared before `project()` in `cmake/ExampleOptions.cmake`. Conan installs Catch2 for host builds; vcpkg selects it through the `tests-catch2` feature.

`scripts/customize-project.py` writes user presets for either manager; see [BUILD.md](../../BUILD.md#customize-the-example-selection).

## Feature Mapping

| CMake option | Conan option | vcpkg feature |
|---|---|---|
| `CPP_STARTER_USE_EMBEDDED_TOOLCHAIN` | No matching recipe option; selected by the ARM cross-build configuration | `embedded` |
| `CPP_STARTER_USE_SLINT` | `use_slint` | `slint` (empty; uses FetchContent) |
| `CPP_STARTER_USE_CATCH2` | test requirement | `tests-catch2` |

The `desktop` vcpkg feature supplies `fmt`, `spdlog`, and `docopt` for host builds. It is omitted for embedded cross builds. The `embedded` feature supplies `fmt` for the bare-metal example. Tests are omitted from cross builds.

## Version Differences

`vcpkg.json` pins the vcpkg baseline to commit `5363acb796e576328288fae60c25304e227e9839` and overrides ports where the requested Conan version is available in that registry history. Some ports use different names or versions:

| Dependency | Conan | vcpkg | Note |
|---|---|---|---|
| docopt | `docopt.cpp/0.6.3` | `docopt` dated `2022-03-15` | Different package/version scheme and exported target |

See the [Conan guide](conan.md) and [vcpkg guide](vcpkg.md) for manager-specific setup and commands.
