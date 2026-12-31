---
description: "Use when designing or reviewing C++ module boundaries, layers, dependencies, or architectural constraints."
applyTo: ["**/*.h", "**/*.hpp", "**/*.cpp", "**/*.cc", "**/*.cxx"]
---

# Architecture

## Design Approach

This repository is a build-composition template, not a layered application. See [the project architecture profile](architecture.instructions.md) for target wiring rules.

## Layer Structure

```text
src/core/        compiled myproject_core library, installed as myproject::core
src/<example>/   optional, independent example executables
test/            Catch2, GoogleTest, and package consumer tests
```

## Layer Rules

- Examples must not depend on each other.
- `myproject_core` must not depend on examples or on non-installed targets; it is a public, installed library.
- Generated sources (protobuf, nanopb, FlatBuffers, Cap'n Proto, gRPC) are produced from schema files inside each example; edit the schema, not the output.

## Key Patterns

- Document patterns required by the project, such as dependency injection, value types, pImpl, allocators, ownership rules, or thread-affinity constraints.
- If a pattern is optional or aspirational, say so. The AI should not treat it as mandatory architecture.

## Architecture Change Rules

- Follow [the shared AI policy](core-policy.instructions.md) for approval and worktree-safety requirements.
- Document high-impact interface, ABI, persistence, protocol, and dependency-direction changes for explicit review.
- When a project adopts the optional `architecture-spec` skill, its user-approved JSON file is the source of truth for declared components, allowed dependencies, and advisory data flows. Run its checker when relevant; propose spec changes separately and never change the spec just to make implementation pass.
- If the repository uses generated code, treat generator inputs as the source of truth and avoid hand-editing generated outputs unless the project explicitly does so.

Project-specific architecture opinions belong in an optional profile unless they are guaranteed for every consumer.
