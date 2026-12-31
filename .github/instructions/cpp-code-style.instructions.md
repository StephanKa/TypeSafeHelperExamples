---
description: "Use when applying this repository's C++ naming and tooling conventions alongside the core C++ style guidance."
applyTo: ["**/*.h", "**/*.hpp", "**/*.cpp", "**/*.cc", "**/*.cxx"]
---

# C++ Profile Overlay

Apply this profile together with [the core C++ style instructions](cpp-core-style.instructions.md). This overlay contains project-specific details only.

## Formatting Tools

- `cmake-format` is the source of truth for CMake files.
- This repository explicitly disables GNU extensions.

## Naming

These conventions match the repository's current clang-tidy naming expectations:

- Classes, structs, enums, enum constants, and type aliases use `CamelCase`.
- Functions, methods, parameters, local variables, and member names use `camelBack`.
- Non-static data members use the `m_` prefix together with `camelBack`, for example `m_exampleValue`.
- Namespaces use `lower_case`.
- Global constants and `constexpr` variables use `UPPER_CASE`.
- Do not start identifiers with `_`.

## Additional Convention

- Prefer `constexpr` over `const` when the value can be computed at compile time and doing so improves the code.
