---
description: "Use for AI-assisted changes involving build configuration, dependencies, generated files, examples, or other high-impact code in this repository."
---

# C++ AI Guardrails

Follow [the shared AI policy](core-policy.instructions.md) for authorization, worktree preservation, and reporting.

These rules are the repository-specific safeguards for AI-assisted work in `TypeSafeHelperExamples`.

## High-Impact Areas

Treat changes in these areas as high impact and require explicit user review when the effect is non-trivial:

- `CMakeLists.txt`, files under `cmake/`, and files under `cmake/presets/`
- `conanfile.py`, Conan option wiring, and Conan-generated preset integration
- `templates/version.hpp.in` and the CMake logic that generates version headers
- `scripts/customize-project.py` and any change that affects example-toggle synchronization
- Cross-compilation files under `cmake/arm-cortex-gnu/` and `src/embedded/`
- `.github/workflows/`, Docker/devcontainer files, and other onboarding or CI surfaces
- Third-party dependency additions or upgrades
- Generated-code or generated-build pipelines
- Concurrency, ownership, allocation, lifetime, and low-level performance code inside the examples

## Forbidden Shortcuts

The AI must not make work appear complete by:

- Disabling warnings, sanitizers, tests, or static-analysis checks without approval
- Relaxing compiler flags or removing `-Werror`-style enforcement without approval
- Deleting failing tests instead of addressing the cause
- Editing generated files in `out/`, Conan-generated files, or IDE-local build directories when generator inputs are the real source of truth
- Changing example-toggle defaults or dependency selection on only one side of the CMake/Conan/vcpkg boundary
- Updating example directories or option names without updating `scripts/customize-project.py` when required

## Build And Tooling Expectations

- Prefer commands documented in `BUILD.md` over guessed commands.
- Keep `compile_commands.json` available whenever the selected preset/generator supports it.
- If a tool is unavailable on the current machine, report that limitation explicitly instead of silently skipping validation.
- When changing build or dependency files, explain the user-visible workflow impact.

## Code Change Expectations

- Be conservative with changes to header dependencies, compile surfaces, and preset defaults.
- Prefer the smallest change that preserves ownership, lifetime, exception-safety, and thread-safety expectations.
- Avoid introducing hidden allocations, implicit copies, or global state changes without a clear reason.
- If a change may affect cross-platform support, example enablement, generated outputs, or dependency provisioning, call it out explicitly.

## Review Escalation

Escalate for review before implementation when a change would:

- Add or replace a third-party library
- Change the package manager or dependency acquisition model
- Modify preset naming, default example selection, or cross-compilation behavior
- Alter generated-file templates, test selection policy, or release artifacts
- Introduce a new architectural pattern rather than following the existing one
