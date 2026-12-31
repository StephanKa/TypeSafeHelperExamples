# Concurrency

<!-- Replace this template with the project's verified execution and synchronization model. -->

## Execution Contexts

| Context | Priority / trigger | Stack or budget | Owner |
| --- | --- | --- | --- |
| `<task, thread, or event loop>` | `<priority and trigger>` | `<stack or budget>` | `<module>` |

## Communication And Ownership

- Prefer the project's established message-passing or synchronization primitives.
- Document ownership and lifetime for shared data, buffers, and asynchronous callbacks.
- State lock ordering, critical-section limits, and the policy for priority inversion when applicable.
- For interrupt handlers, list allowed operations and prohibited blocking or scheduling behavior.
- Give blocking operations finite timeouts or explain why they cannot block.

## Verification

- Identify host tests, race checks, stress tests, and hardware tests that cover concurrency behavior.
- Document assumptions that cannot be verified by host tests.
