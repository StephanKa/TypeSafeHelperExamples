# AGENTS.md — Project Guide for AI Agents

This file is the project-specific source of truth for repository layout, active bootstrap profiles, and instruction pointers for `TypeSafeHelperExamples`.

## Project Overview

`TypeSafeHelperExamples` provides reusable type-safe C++ helpers and examples.

It is not a single product binary. The repository is a library and example collection that demonstrates reusable CMake + Conan 2 and vcpkg dependency workflows with:

- strict warning and static-analysis support
- sanitizer support
- multiple compiler and platform presets
- Docker/devcontainer onboarding
- multiple optional example sub-projects behind CMake options

High-impact areas in this repository are build scripts, preset files, dependency definitions, generated-file templates, cross-compilation support, CI/workflow files, and the helper script that keeps optional examples in sync.

## Repository Structure

```text
.
├── CMakeLists.txt, CMakePresets.json, conanfile.py, vcpkg*.json
├── cmake/              # modules, presets, dependency providers, toolchains
├── src/core/           # compiled library; other src/<example>/ are optional
├── test/               # unit and package-consumer test surfaces
├── docs/, templates/, profiles/
├── scripts/, docker/, .devcontainer/
├── .github/            # agents, instructions, skills, prompts, workflows
├── .ai/agents/         # detailed role guidance
└── bootstrap-manifest.json
```

## Tech Stack

| Concern | Tool / Library |
|---|---|
| Language standard | C++17 / C++20 / C++23 / C++26, selected through CMake |
| Build system | CMake 4.0.0+ (CPS/SBOM 4.3+; instrumentation 4.4+) |
| Package managers | Conan 2 by default via `cmake-conan`; vcpkg via explicit presets and manifest mode |
| Unit testing | Catch2 and GoogleTest |
| Unified test runner | CTest |
| Static analysis | clang-tidy, cppcheck, include-what-you-use |
| Formatting | clang-format, cmake-format |
| Documentation | Doxygen + Graphviz |
| Tooling support | ccache / sccache, Docker, VS Code devcontainer |
| Cross-compilation | ARM Cortex-M4 GNU toolchain example |

### Active Profiles

- Core C++ bootstrap
- `cpp-example-project` project overlay, mapped into `.github/instructions/`; see [its profile guide](profiles/cpp-example-project/README.md)

## Quick Start

The minimal presets disable optional examples while keeping the core and enabled test frameworks:

```powershell
cmake --preset windows-2022-msvc-debug-minimal
cmake --build --preset build-windows-2022-msvc-debug-minimal
ctest --preset test-windows-2022-msvc-debug-minimal
```

Linux CI equivalents use `unixlike-gcc-14-debug-minimal` or `unixlike-clang-22-debug-minimal`. See `BUILD.md` for platform prerequisites and dependency-manager variants.

## Repository-Specific Constraints

- `BUILD.md` is the source of truth for configure, build, test, and analysis commands.
- `templates/version.hpp.in` is the source for the generated version header under the active build directory.
- `src/core/` builds and installs the compiled `myproject::core` library and its public headers.
- `cmake/ExampleOptions.cmake`, `src/CMakeLists.txt`, `test/CMakeLists.txt`, `conanfile.py`, `vcpkg.json`, and `scripts/customize-project.py` must stay aligned when example toggles change.
- Preset files under `cmake/presets/`, Conan options, and vcpkg features are part of the public developer workflow and require careful review.
- Cross-compiling builds intentionally differ from host builds and may skip test execution.
- Run `pre-commit run --all-files` for formatting and repository checks; see `BUILD.md` for build and test commands.

## Agent Team

Role guides live under `.ai/agents/`; VS Code agent wrappers live under `.github/agents/`.

Available roles are Product Owner, Requirements Engineer, Architect, ADR Expert, Coder, Tester, Reviewer, Verify, Debug Expert, Static Analysis Triage, Security Review, API/ABI Guardian, Concurrency Expert, Safety Compliance Expert, Simplify, Modernization Expert, Performance Expert, Embedded Systems Expert, QEMU Expert, Dev Container Expert, Toolsmith, CMake Packaging Expert, Documentation Writer, and Commit Review. Each has a VS Code entry point and a detailed role guide.

## General Agent Rules

- Follow `.github/instructions/core-policy.instructions.md` for shared authorization, preservation, and reporting rules.
- Do not guess build commands when `BUILD.md` already documents them.
- Treat changes to `.github/`, `.ai/`, `AGENTS.md`, and `BUILD.md` as repository-meta changes and keep them isolated from unrelated feature work when practical.
- Do not edit generated build output, Conan-generated files, or IDE-local build directories unless the task is explicitly about regenerating or debugging them.
- Escalate for explicit review before adding dependencies, changing preset naming, changing warning policy, or altering example-toggle wiring.

## C++ Qualified Names in Chat

When mentioning C++ qualified names (namespaces or types) in chat, write them in a fenced code block to avoid the VS Code chat rendering issue where `::` inside inline code can be interpreted as a search link.

## Detailed Instructions

| Topic | File |
|---|---|
| Shared AI policy | `.github/instructions/core-policy.instructions.md` |
| Agent context design | `.github/instructions/agent-context.instructions.md` |
| Core Architecture | `.github/instructions/core-architecture.instructions.md` |
| Core Build & Dependencies | `.github/instructions/core-build-and-dependencies.instructions.md` |
| Core Testing | `.github/instructions/core-testing.instructions.md` |
| Build & Dependencies | `.github/instructions/build-and-dependencies.instructions.md` |
| Architecture | `.github/instructions/architecture.instructions.md` |
| Testing | `.github/instructions/testing.instructions.md` |
| Core C++ Style | `.github/instructions/cpp-core-style.instructions.md` |
| C++ Profile Overlay | `.github/instructions/cpp-code-style.instructions.md` |
| C++ AI Guardrails | `.github/instructions/cpp-ai-guardrails.instructions.md` |
| Domain Model | `.github/instructions/domain-model.instructions.md` |
| Git Workflow | `.github/instructions/git-workflow.instructions.md` |
| Documentation | `.github/instructions/documentation.instructions.md` |

## Skills

| Skill | File | Trigger |
|---|---|---|
| Git Commit | `.github/skills/git-commit/SKILL.md` | `/git-commit` or "commit changes" |
| Documentation Review | `.github/skills/doc-review/SKILL.md` | `/doc-review` or "review documentation" |
| Feature Plan | `.github/skills/feature-plan/SKILL.md` | Plan a feature or define acceptance criteria |
| Execute Plan | `.github/skills/execute-plan/SKILL.md` | Implement an explicitly approved plan |
| Context Review | `.github/skills/context-review/SKILL.md` | Review or audit agent context |
| Bootstrap Adoption | `.github/skills/bootstrap-adopt/SKILL.md` | Plan initial adoption of the assistant bootstrap |
| Bootstrap Update | `.github/skills/bootstrap-update/SKILL.md` | Plan and preview an approved bootstrap update |
| Bug Fix and Regression | `.github/skills/bug-fix-regression/SKILL.md` | Reproduce and fix a bug with regression coverage |
| CMake CPS and SBOM | `.github/skills/cmake-cps-sbom/SKILL.md` | Review CMake package exports and SBOM support |
| Documentation Change | `.github/skills/documentation-change/SKILL.md` | Plan and execute a documentation change |
| Implementation Review | `.github/skills/implementation-review/SKILL.md` | Coordinate an explicitly requested implementation review |
| Release Readiness | `.github/skills/release-readiness/SKILL.md` | Check release evidence and readiness |
| EARS Requirements | `.github/skills/requirements-ears/SKILL.md` | Write, review, trace, or migrate EARS requirements |
| Requirements Review | `.github/skills/requirements-review/SKILL.md` | Coordinate requirements drafting and review |
| Architecture Specification | `.github/skills/architecture-spec/SKILL.md` | Define and check a user-approved architecture contract |
| Prose Checker | `.github/skills/prose-checker/SKILL.md` | Check Markdown documents or drafts with Vale and Hunspell |
| Quality Scale | `.github/skills/quality-scale/SKILL.md` | Verify an opted-in project quality tier using recorded evidence |

## Prompts

| Prompt | File | Trigger |
|---|---|---|
| Adopt Bootstrap | `.github/prompts/adopt-bootstrap.prompt.md` | Plan an initial bootstrap adoption |
| Update Bootstrap | `.github/prompts/update-bootstrap.prompt.md` | Plan an upstream bootstrap update |
