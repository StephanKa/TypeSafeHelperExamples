---
description: "Use when documenting domain entities, invariants, validation, persistence, or protocol rules for a project with a meaningful domain model."
---

# Domain Model

Only keep this file in a consuming repository if the project has a meaningful domain model that needs durable documentation.

For infrastructure-heavy or tool-heavy repositories, this file may be unnecessary.

If you do keep it, document:

- Core domain entities and value types
- Invariants that code must preserve
- Repository or service contracts
- Validation rules and error-reporting expectations
- Persistence or protocol constraints that affect behavior

Project-specific domain rules should be written here only after replacing this placeholder completely.
