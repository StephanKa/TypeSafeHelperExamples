# Error Handling

<!-- Replace this template with the project's verified error policy. Remove mechanisms that do not apply. -->

## Error Categories

| Situation | Mechanism | Owner of the decision |
| --- | --- | --- |
| Expected operational failure | `<result type or status>` | `<layer>` |
| Invalid input or violated invariant | `<validation or assertion policy>` | `<layer>` |
| Unrecoverable system failure | `<fault or shutdown policy>` | `<owner>` |

## Rules

- Name the project's error representation and how callers must propagate or handle it.
- State where errors are translated, retried, reported, or escalated.
- Define whether results may be ignored and how that is enforced.
- Bound retries and describe what happens when recovery fails.
- Do not document placeholder helpers as real APIs; verify names against the codebase.

## Verification

- Identify tests for error values, propagation, and recovery decisions.
- State which failures require integration or hardware validation.
