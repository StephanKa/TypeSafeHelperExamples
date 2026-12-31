# Requirements

<!-- Replace this starter with the project's approved requirements and conventions. -->

## Scope

- System or product:
- Source of approved scope:
- Requirements owner:
- Applicable architecture and interface references:

## Features and Options

| Feature ID | Feature | Selection | Parent stakeholder IDs | Description |
| --- | --- | --- | --- | --- |
| `FEAT-<NAME>` | <name> | Mandatory / Optional | [STK-001](#stk-001) | <scope and selection boundary> |

## Stakeholder Requirements

<a id="stk-001"></a>
### STK-001 - <short title>

- Statement: The <system> shall <stakeholder outcome>.
- Pattern: Ubiquitous
- Parent: None
- Feature/Option: <ID or shared baseline>
- Verification: <test, analysis, inspection, or demonstration>
- Status: Proposed
- Rationale: <need or source>

## System Requirements

<a id="sys-001"></a>
### SYS-001 - <short title>

- Statement: <EARS statement>
- Pattern: <EARS pattern>
- Parent: [STK-001](#stk-001)
- Feature/Option: `FEAT-<NAME>` (Mandatory / Optional)
- Allocated to: <subsystem IDs or names>
- Verification: <method and acceptance criteria>
- Status: Proposed
- Rationale: <why this behavior is needed>

## Subsystem Requirements

<a id="sub-example-001"></a>
### SUB-EXAMPLE-001 - <short title>

- Statement: <EARS statement>
- Pattern: <EARS pattern>
- Parent: [SYS-001](#sys-001)
- Feature/Option: `FEAT-<NAME>` (Mandatory / Optional)
- Allocated to: <one subsystem>
- Verification: <method and acceptance criteria>
- Status: Proposed
- Rationale: <allocation or derivation rationale>

## Traceability

### System-to-Subsystem Requirements Overview

Replace these example rows with project trace data. Include each system requirement once and list all allocated subsystem requirements in the same row. Explain any system requirement with no subsystem allocation.

| System Requirement | Subsystem Requirements |
| --- | --- |
| [SYS-001](#sys-001) | [SUB-EXAMPLE-001](#sub-example-001) |
| [SYS-LOG-001](#sys-log-001) | [SUB-COMPRESSION-001](#sub-compression-001), [SUB-STORAGE-001](#sub-storage-001) |

### Parent-Child Traceability

Use one row per parent. When a system requirement maps to multiple subsystem requirements, list all of their linked IDs in that row's `Child IDs` cell.

| Parent ID | Child IDs | Coverage or allocation note |
| --- | --- | --- |
| [STK-001](#stk-001) | [SYS-001](#sys-001) | <coverage note> |
| [SYS-001](#sys-001) | [SUB-EXAMPLE-001](#sub-example-001) | <allocation note> |
| [STK-LOG-001](#stk-log-001) | [SYS-LOG-001](#sys-log-001) | Optional feature example. |
| [SYS-LOG-001](#sys-log-001) | [SUB-COMPRESSION-001](#sub-compression-001), [SUB-STORAGE-001](#sub-storage-001) | Optional feature allocations. |

### System Verification Traceability

Replace these example rows with project trace data. Link every related test file or test case directly (for example, `[test_case](../tests/test_file.cpp#test_case)`); if no tests apply, state that and name the verification method.

| System Requirement | Subsystem Requirements | Related Tests |
| --- | --- | --- |
| [SYS-001](#sys-001) | [SUB-EXAMPLE-001](#sub-example-001) | No related tests; verification by inspection. |
| [SYS-LOG-001](#sys-log-001) | [SUB-COMPRESSION-001](#sub-compression-001), [SUB-STORAGE-001](#sub-storage-001) | No related tests; verification by inspection. |

## Open Questions

| Question ID | Question / TBD | Affected requirement IDs | Owner | Resolution |
| --- | --- | --- | --- | --- |
| `TBD-001` | <unresolved value, boundary, or decision> | [SYS-001](#sys-001) | <owner> | Open |

## Optional Feature Example

This illustrative example shows one optional feature allocated to two subsystems. Replace its IDs and behavior; it is not a project requirement.

**Feature:** `FEAT-LOG-COMPRESSION` (Optional)

| Feature ID | Feature | Selection | Parent stakeholder IDs | Description |
| --- | --- | --- | --- | --- |
| `FEAT-LOG-COMPRESSION` | Log compression | Optional | [STK-LOG-001](#stk-log-001) | Reduce storage used by retained log segments when enabled. Example only. |

<a id="stk-log-001"></a>
### STK-LOG-001 - Reduce storage used by retained logs

- Statement: The logging system shall provide a way to reduce the storage used by retained log segments.
- Pattern: Ubiquitous
- Parent: None
- Feature/Option: `FEAT-LOG-COMPRESSION` (Optional)
- Verification: Demonstration that the optional feature can be selected and enabled.
- Status: Proposed
- Rationale: Illustrative stakeholder need.

<a id="sys-log-001"></a>
### SYS-LOG-001 - Compress completed log segments

- Statement: Where log compression is included, the logging system shall compress each completed log segment before storage.
- Pattern: Optional feature
- Parent: [STK-LOG-001](#stk-log-001)
- Feature/Option: `FEAT-LOG-COMPRESSION` (Optional)
- Allocated to: Compression, Storage
- Verification: Inspect the design specification to confirm each completed segment is compressed before the storage subsystem receives it.
- Status: Proposed
- Rationale: Illustrative optional capability.

<a id="sub-compression-001"></a>
### SUB-COMPRESSION-001 - Produce compressed segments

- Statement: Where log compression is included, the compression subsystem shall produce one compressed segment for each completed log segment it receives.
- Pattern: Optional feature
- Parent: [SYS-LOG-001](#sys-log-001)
- Feature/Option: `FEAT-LOG-COMPRESSION` (Optional)
- Allocated to: Compression
- Verification: Inspect the subsystem specification to confirm each completed input produces exactly one compressed output segment.
- Status: Proposed
- Rationale: Illustrative allocation of [SYS-LOG-001](#sys-log-001).

<a id="sub-storage-001"></a>
### SUB-STORAGE-001 - Store compressed segments

- Statement: Where log compression is included, the storage subsystem shall persist each compressed segment it receives.
- Pattern: Optional feature
- Parent: [SYS-LOG-001](#sys-log-001)
- Feature/Option: `FEAT-LOG-COMPRESSION` (Optional)
- Allocated to: Storage
- Verification: Inspect the storage specification to confirm each received compressed segment is persisted.
- Status: Proposed
- Rationale: Illustrative allocation of `SYS-LOG-001`.
