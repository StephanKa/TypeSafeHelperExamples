# vcpkg

vcpkg is an opt-in alternative to Conan. Presets ending in `-vcpkg` select manifest mode, set `CPP_STARTER_DEPENDENCY_PROVIDER=vcpkg`, and point CMake at `$env{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake`. Conan remains the default for all existing presets.

## Install

Install or check out vcpkg at the baseline recorded in `vcpkg.json`, bootstrap it, and set `VCPKG_ROOT` to that checkout. For PowerShell:

```powershell
$env:VCPKG_ROOT = "C:\src\vcpkg"
git clone https://github.com/microsoft/vcpkg.git $env:VCPKG_ROOT
git -C $env:VCPKG_ROOT checkout 5363acb796e576328288fae60c25304e227e9839
& "$env:VCPKG_ROOT\bootstrap-vcpkg.bat" -disableMetrics
```

For faster repeated builds, set a writable binary cache, for example:

```powershell
$env:VCPKG_DEFAULT_BINARY_CACHE = "$env:LOCALAPPDATA\vcpkg\archives"
```

## Configure

Use a dedicated preset; the manifest features are derived from the same CMake options used by Conan:

```powershell
cmake --preset windows-2022-msvc-debug-vcpkg
cmake --build --preset build-windows-2022-msvc-debug-vcpkg
ctest --preset test-windows-2022-msvc-debug-vcpkg
```

Available vcpkg presets:

| Configure preset | Triplet | Build preset | Test preset |
|---|---|---|---|
| `windows-2022-msvc-debug-vcpkg`, `windows-2022-msvc-release-vcpkg` | `x64-windows-static-md` (static libraries, dynamic CRT) | yes | yes |
| `unixlike-gcc-15-debug-vcpkg`, `unixlike-gcc-15-release-vcpkg` | `x64-linux` | yes | yes |
| `unixlike-clang-22-debug-vcpkg`, `unixlike-clang-22-release-vcpkg` | `x64-linux` | yes | yes |
| `gcc-arm-debug-vcpkg`, `gcc-arm-release-vcpkg` | `arm-none-eabi-cortex-m4`, host `x64-linux` | yes | no |

The Windows presets turn off Slint. The Linux GCC and Clang presets inherit the shared host selection. Enable Slint explicitly with:

```powershell
cmake --preset windows-2022-msvc-debug-vcpkg -DCPP_STARTER_USE_SLINT=ON
```

vcpkg installs dependencies under `out/vcpkg_installed/<preset>/`. Its archive cache is independent of Conan's `~/.conan2` cache.

## ARM

`gcc-arm-*-vcpkg` uses the `arm-none-eabi-cortex-m4` overlay triplet, chainloads the Cortex-M4 toolchain, and enables the embedded example. Its host triplet is fixed to `x64-linux`, so it requires a Linux x64 host. ARM configurations exclude desktop and test packages and do not install the `myproject::core` package.

## Updating The Baseline

Update `builtin-baseline` and any version overrides together, then validate the selected feature combinations with the vcpkg presets and review port target names. Keep the dependency differences in the [overview](README.md) accurate. The CI setup action reads the baseline directly from `vcpkg.json`; update the pinned `VCPKG_BASELINE` build argument in both container Dockerfiles at the same time.
