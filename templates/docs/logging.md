# Logging And Tracing

<!-- Replace this template with the project's actual logging backend and context restrictions. -->

## Policy By Context

| Context | Allowed mechanism | Constraints |
| --- | --- | --- |
| `<normal execution>` | `<logging API>` | `<levels, rate limits, blocking policy>` |
| `<interrupt or deadline path>` | `<trace API or none>` | `<bounded operation>` |
| `<fault handler>` | `<persistent or deferred mechanism>` | `<available resources>` |

## Rules

- Document compile-time/runtime filtering and the default production level.
- State buffering, overflow, backpressure, and drain behavior.
- Define what data must never be logged and the expected event format.
- Avoid unbounded or blocking output in latency-sensitive contexts.
- Identify how host tests capture or inspect emitted events.
