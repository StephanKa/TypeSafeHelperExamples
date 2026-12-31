---
description: "Use when adding tests or validating changes across CTest, unit-test, and cross-compilation surfaces."
---

# Testing

Apply this project profile together with [core testing guidance](core-testing.instructions.md); exact test commands remain in `BUILD.md`.

For exact test commands, use [BUILD.md](../../BUILD.md).

## Test Surfaces

This repository maintains several distinct validation surfaces:

- Catch2 unit tests under `test/catch2/`
- GoogleTest unit tests under `test/gtest/`
- CTest as the normal unified runner for host builds
- `example.<name>` smoke tests registered inside enabled `src/<example>/CMakeLists.txt` files
- package install, classic/CPS consumer (`test/package_consumer/`), and optional SBOM (`test/package_sbom_check.cmake`) tests wired in `test/CMakeLists.txt`
- compile-time and constexpr-style coverage inside the unit-test suites

## Execution Model

- Normal host builds run tests through the matching CTest preset.
- Cross-compiling configurations do not build or run the normal test suites locally.

## Change Expectations

- New behavior should normally be covered in at least one of the normal unit-test surfaces.
- If a change affects example-toggle wiring, presets, or generated build behavior, validate more than a single target compile.
- Do not add a new test framework casually. This repository already supports multiple test surfaces.

## Test Selection Rules

- Do not weaken assertions, delete failing tests, or silently skip mandatory suites to make a change appear complete.
- If a test only applies to a subset of presets or platforms, document that limitation instead of pretending the suite is universally runnable.
- If a change touches cross-compiling support, note explicitly that host CTest runs do not validate that path.
