# Real-Time Behavior

<!-- Use only for deadline-sensitive systems. Replace estimates with measured values and remove inapplicable rules. -->

## Deadline Budget

| Activity | Criticality | Period / deadline | Budget | Measured worst case | Method / target |
| --- | --- | --- | --- | --- | --- |
| `<activity>` | `<hard, firm, or soft>` | `<period and deadline>` | `<budget and units>` | `<value or unknown>` | `<measurement method>` |

## Rules

- Identify deadline paths and their bounded-work, allocation, blocking, and logging constraints.
- Record how worst-case behavior is measured and on which build and hardware.
- Clearly label estimates; host tests do not establish target timing.
- Define how deadline misses are detected, counted, and handled.
- Describe the required performance impact report for changes to a deadline path.

## Verification

- Link or name the target-side timing check and its acceptance threshold.
- State which budgets a proposed change affects and how that was determined.
