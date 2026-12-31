# Requirements

## Scope

- System or product: TypeSafeHelperExamples C++ library and example repository

- Source of approved scope: Not yet recorded

- Requirements owner: TBD-001

- Applicable architecture and interface references: [Repository architecture](../AGENTS.md), [source modules](../src/CMakeLists.txt), [test suite](../test/CMakeLists.txt), and [build workflow](../BUILD.md)

This document records requirements derived from the implemented host and optional example surfaces. Existing implementation-derived requirements remain Proposed until the repository owner approves them. The explicitly approved type-safety feature below is recorded as Approved.

## Features and Options

| Feature ID | Feature | Selection | Parent stakeholder IDs | Description |
| --- | --- | --- | --- | --- |
| `FEAT-CORE` | Core library | Mandatory | [STK-001](#stk-001) | Provide the core package API and compiled version information for host builds. |
| `FEAT-UNITS` | Physical quantities and conversions | Mandatory | [STK-002](#stk-002) | Provide tagged quantities and checked conversion helpers. |
| `FEAT-CONTEXT` | Execution context separation | Mandatory | [STK-003](#stk-003) | Separate ISR and thread context types and entry wrappers. |
| `FEAT-STORAGE` | Persistent layout migration | Mandatory | [STK-004](#stk-004) | Validate storage layouts and migrate compatible record types. |
| `FEAT-BUDGET` | Resource budgets | Mandatory | [STK-005](#stk-005) | Validate and allocate compile-time task memory and block budgets. |
| `FEAT-CONFIG` | Validated configuration | Mandatory | [STK-006](#stk-006) | Require configuration fields before construction and reject invalid baud values. |
| `FEAT-PACKAGING` | Package consumers | Mandatory | [STK-007](#stk-007) | Make host libraries available through CMake package consumers. |
| `FEAT-EMBEDDED` | ARM embedded example | Optional | [STK-008](#stk-008) | Build the Cortex-M4 example only when the embedded toolchain option is selected. |
| `FEAT-SLINT` | Deprecated Slint UI example | Optional | [STK-009](#stk-009) | Retained only as deprecated traceability history; no Slint implementation remains. |
| `FEAT-TYPESAFE` | Embedded type-safety helpers | Mandatory | [STK-010](#stk-010) | Provide wrap-safe deadlines, typed flags, strong values, checked state machines, and hardware mock concepts. |
| `FEAT-SLINT-REMOVAL` | Slint removal | Mandatory | [STK-011](#stk-011) | Keep Slint source, options, package mappings, presets, and CI jobs absent. |

## Stakeholder Requirements

<a id="stk-001"></a>
### STK-001 - Expose a reusable core library

- Statement: The repository shall provide a reusable core library with observable version and compiled utility behavior.
- Pattern: Ubiquitous
- Parent: None
- Feature/Option: `FEAT-CORE` (Mandatory)
- Verification: Build and run the core and package-consumer tests.
- Status: Proposed
- Rationale: Source modules build and package a dedicated core library for host use.

<a id="stk-002"></a>
### STK-002 - Prevent unsafe unit mixing

- Statement: The library shall represent distinct physical quantities with compile-time type separation and checked conversions.
- Pattern: Ubiquitous
- Parent: None
- Feature/Option: `FEAT-UNITS` (Mandatory)
- Verification: Compile-time and runtime unit tests for type separation, arithmetic, and conversion errors.
- Status: Proposed
- Rationale: The units API is designed for type-safe embedded and host calculations.

<a id="stk-003"></a>
### STK-003 - Protect execution context boundaries

- Statement: The library shall distinguish ISR and thread context values so handlers receive only the context appropriate to their entry wrapper.
- Pattern: Ubiquitous
- Parent: None
- Feature/Option: `FEAT-CONTEXT` (Mandatory)
- Verification: Compile-time invocable checks and execution-context runtime tests.
- Status: Proposed
- Rationale: Execution context misuse is a safety-sensitive boundary in embedded software.

<a id="stk-004"></a>
### STK-004 - Support stable persisted record evolution

- Statement: The library shall allow records to declare storage layouts and expose migration between compatible versions.
- Pattern: Ubiquitous
- Parent: None
- Feature/Option: `FEAT-STORAGE` (Mandatory)
- Verification: Compile-time layout and migration checks plus runtime migration tests.
- Status: Proposed
- Rationale: Persisted configuration must preserve record structure and migration intent.

<a id="stk-005"></a>
### STK-005 - Detect resource-budget violations

- Statement: The library shall calculate and expose task stack and block budgets at compile time.
- Pattern: Ubiquitous
- Parent: None
- Feature/Option: `FEAT-BUDGET` (Mandatory)
- Verification: Compile-time package-consumer checks and resource-budget example checks.
- Status: Proposed
- Rationale: Embedded systems need resource requirements known before runtime.

<a id="stk-006"></a>
### STK-006 - Reject incomplete or invalid configuration

- Statement: The library shall prevent constructing configuration until required fields are present and valid.
- Pattern: Ubiquitous
- Parent: None
- Feature/Option: `FEAT-CONFIG` (Mandatory)
- Verification: Compile-time builder checks and validated-configuration tests.
- Status: Proposed
- Rationale: Invalid configuration should fail before runtime use.

<a id="stk-007"></a>
### STK-007 - Support package consumers

- Statement: Host builds shall expose the implemented libraries as CMake package targets that independent consumers can compile and link.
- Pattern: Ubiquitous
- Parent: None
- Feature/Option: `FEAT-PACKAGING` (Mandatory)
- Verification: Configure and run the package-consumer test surface.
- Status: Proposed
- Rationale: Package exports are a supported repository integration surface.

<a id="stk-008"></a>
### STK-008 - Preserve an optional embedded path

- Statement: Where the embedded toolchain feature is included, the repository shall provide an ARM Cortex-M4 example for cross builds.
- Pattern: Optional feature
- Parent: None
- Feature/Option: `FEAT-EMBEDDED` (Optional)
- Verification: Inspection of cross-build presets and the optional embedded CMake target.
- Status: Proposed
- Rationale: Cross-compiling intentionally differs from the host build path.

<a id="stk-009"></a>
### STK-009 - Preserve an optional Slint path

- Statement: Where the Slint feature is included, the repository shall provide a Slint example.
- Pattern: Optional feature
- Parent: None
- Feature/Option: `FEAT-SLINT` (Optional)
- Verification: Inspection of example option wiring and configure/build results for the Slint preset.
- Status: Deprecated
- Rationale: The Slint UI example has been removed from the repository and is not part of the supported feature set.

<a id="stk-010"></a>
### STK-010 - Provide reusable embedded type-safety helpers

- Statement: The repository shall provide reusable helpers that prevent clock-domain mixing, enum-domain flag mixing, exact-type wrapping mistakes, incomplete state-machine tables, and unstructured hardware driver dependencies.
- Pattern: Ubiquitous
- Parent: None
- Feature/Option: `FEAT-TYPESAFE` (Mandatory)
- Verification: Compile-time static assertions and runtime Catch2/package-consumer tests.
- Status: Approved
- Rationale: Embedded type-safety helpers should make invalid API combinations fail before hardware integration.

<a id="stk-011"></a>
### STK-011 - Remove the Slint example surface

- Statement: If Slint integration is present, then the repository shall remove Slint source, build options, dependency mappings, presets, and CI jobs.
- Pattern: Unwanted behaviour
- Parent: None
- Feature/Option: `FEAT-SLINT-REMOVAL` (Mandatory)
- Verification: Repository-wide inspection and pre-commit validation.
- Status: Approved
- Rationale: The explicit repository decision removes Slint rather than retaining it as an optional example.

## System Requirements

<a id="sys-001"></a>
### SYS-001 - Return core factorial values

- Statement: The core library shall return the factorial of a representable nonnegative integer in constant or compiled time.
- Pattern: Ubiquitous
- Parent: [STK-001](#stk-001)
- Feature/Option: `FEAT-CORE` (Mandatory)
- Allocated to: Core library
- Verification: Test factorial values 0, 1, 2, 3, and 10 in runtime and constexpr tests.
- Status: Proposed
- Rationale: Factorial behavior is the core API demonstration and is implemented as constexpr library code.

<a id="sys-002"></a>
### SYS-002 - Expose compiled version information

- Statement: The core library shall expose a non-empty generated version string through the package API.
- Pattern: Ubiquitous
- Parent: [STK-001](#stk-001)
- Feature/Option: `FEAT-CORE` (Mandatory)
- Allocated to: Core library
- Verification: Run the core package-consumer test and inspect the generated version template.
- Status: Proposed
- Rationale: Consumers need a stable version interface from the compiled core target.

<a id="sys-003"></a>
### SYS-003 - Preserve quantity type separation

- Statement: The units library shall prevent arithmetic or comparison between quantities with different tags.
- Pattern: Ubiquitous
- Parent: [STK-002](#stk-002)
- Feature/Option: `FEAT-UNITS` (Mandatory)
- Allocated to: Units library
- Verification: Compile-time static assertions for accepted and rejected quantity operations.
- Status: Proposed
- Rationale: Tags distinguish physical quantities even when their representations are the same.

<a id="sys-004"></a>
### SYS-004 - Report conversion failures

- Statement: If a conversion is invalid or out of range, then the units library shall return an `expected` result containing a defined conversion error.
- Pattern: Unwanted behaviour
- Parent: [STK-002](#stk-002)
- Feature/Option: `FEAT-UNITS` (Mandatory)
- Allocated to: Units library
- Verification: Runtime unit tests for invalid scales, ranges, non-finite values, and overflow.
- Status: Proposed
- Rationale: Conversion APIs must provide explicit error results instead of silent wrapping.

<a id="sys-005"></a>
### SYS-005 - Invoke handlers through matching context entry wrappers

- Statement: The execution-context library shall invoke a null-checked handler template with exactly one matching ISR or thread context object.
- Pattern: Ubiquitous
- Parent: [STK-003](#stk-003)
- Feature/Option: `FEAT-CONTEXT` (Mandatory)
- Allocated to: Execution-context library
- Verification: Compile-time context separability checks and execution-context runtime tests.
- Status: Proposed
- Rationale: Context wrappers prevent handlers from crossing ISR and thread boundaries accidentally.

<a id="sys-006"></a>
### SYS-006 - Require standard-layout storage records

- Statement: A versioned storage layout shall accept only standard-layout, trivially copyable records whose size equals the declared expected size.
- Pattern: Ubiquitous
- Parent: [STK-004](#stk-004)
- Feature/Option: `FEAT-STORAGE` (Mandatory)
- Allocated to: Persistent-storage library
- Verification: Compile-time layout and type checks plus persistent-storage tests.
- Status: Proposed
- Rationale: Raw persistent layouts require predictable size and representation.

<a id="sys-007"></a>
### SYS-007 - Migrate matching record types

- Statement: While a migration from the old record type to the new record type is defined, the persistent-storage library shall return the migrated record.
- Pattern: State-driven
- Parent: [STK-004](#stk-004)
- Feature/Option: `FEAT-STORAGE` (Mandatory)
- Allocated to: Persistent-storage library
- Verification: Compile-time migratable checks and runtime migration tests.
- Status: Proposed
- Rationale: Compile-time constraints should reject migrations with no matching callable function.

<a id="sys-008"></a>
### SYS-008 - Sum task budgets without overflow

- Statement: If a stack or block total would overflow `size_t`, then the resource-budget system shall reject the budget summary.
- Pattern: Unwanted behaviour
- Parent: [STK-005](#stk-005)
- Feature/Option: `FEAT-BUDGET` (Mandatory)
- Allocated to: Resource-budget library
- Verification: Compile-time overflow checks and package-consumer static assertions.
- Status: Proposed
- Rationale: Overflowing totals would invalidate an embedded resource budget.

<a id="sys-009"></a>
### SYS-009 - Allocate task storage from declared stack budgets

- Statement: Task storage shall contain a byte array whose size equals the task's declared stack quantity and is aligned to at least eight bytes.
- Pattern: Ubiquitous
- Parent: [STK-005](#stk-005)
- Feature/Option: `FEAT-BUDGET` (Mandatory)
- Allocated to: Resource-budget library
- Verification: Compile-time task-storage size and alignment assertions.
- Status: Proposed
- Rationale: Task storage allocation follows the declared compile-time stack budget.

<a id="sys-010"></a>
### SYS-010 - Build only complete valid configurations

- Statement: When baud and pin fields are both set, the configuration builder shall produce a configuration unless the baud value is zero.
- Pattern: Complex
- Parent: [STK-006](#stk-006)
- Feature/Option: `FEAT-CONFIG` (Mandatory)
- Allocated to: Validated-configuration library
- Verification: Compile-time builder completeness and valid-baud checks plus runtime value checks.
- Status: Proposed
- Rationale: The builder is implemented as a compile-time state machine with build-time validation.

<a id="sys-011"></a>
### SYS-011 - Provide host CMake package targets

- Statement: Host builds shall install and export the core and implemented header-only libraries under the `myproject::` target namespace.
- Pattern: Ubiquitous
- Parent: [STK-007](#stk-007)
- Feature/Option: `FEAT-PACKAGING` (Mandatory)
- Allocated to: CMake packaging and source targets
- Verification: Package-consumer configure/build/test checks.
- Status: Proposed
- Rationale: The repository architecture exposes package targets to independent consumers.

<a id="sys-012"></a>
### SYS-012 - Select embedded example on cross-build only

- Statement: Where the embedded toolchain feature is included, the repository shall build the Cortex-M4 example for active cross builds.
- Pattern: Optional feature
- Parent: [STK-008](#stk-008)
- Feature/Option: `FEAT-EMBEDDED` (Optional)
- Allocated to: Embedded example
- Verification: Configure and inspect the documented ARM cross-build presets.
- Status: Proposed
- Rationale: Cross-compiling returns after selecting the embedded example.

<a id="sys-013"></a>
### SYS-013 - Select Slint example only when enabled

- Statement: Where the Slint feature is included, the repository shall add the Slint subdirectory to the host build.
- Pattern: Optional feature
- Parent: [STK-009](#stk-009)
- Feature/Option: `FEAT-SLINT` (Optional)
- Allocated to: Slint example
- Verification: Inspect CMake option propagation and configure a preset with the option enabled.
- Status: Deprecated
- Rationale: The Slint option and source integration have been removed.

<a id="sys-015"></a>
### SYS-015 - Keep Slint absent from the repository

- Statement: If repository configuration or source is inspected, then no active Slint source, build option, dependency mapping, preset, or CI target shall remain.
- Pattern: Unwanted behaviour
- Parent: [STK-011](#stk-011)
- Feature/Option: `FEAT-SLINT-REMOVAL` (Mandatory)
- Allocated to: Repository CMake, dependency, CI, source, and documentation surfaces
- Verification: Repository-wide reference inspection and pre-commit validation.
- Status: Approved
- Rationale: Active Slint wiring must not remain after the example is removed.

<a id="sys-014"></a>
### SYS-014 - Provide coherent type-safety helper modules

- Statement: The host build shall provide deadline, typed-flags, strong-value, state-machine, and hardware-concept modules with CMake targets and package-consumer coverage.
- Pattern: Ubiquitous
- Parent: [STK-010](#stk-010)
- Feature/Option: `FEAT-TYPESAFE` (Mandatory)
- Allocated to: Deadline, typed-flags, strong-value, state-machine, and hardware modules
- Verification: Compile-time tests, runtime Catch2 tests, standalone examples, and package-consumer builds.
- Status: Approved
- Rationale: The helper modules form one mandatory type-safety feature surface with consistent CMake integration.

## Subsystem Requirements

<a id="sub-core-001"></a>
### SUB-CORE-001 - Provide core factorial API

- Statement: The core subsystem shall expose `factorial` through its public headers and compiled library target.
- Pattern: Ubiquitous
- Parent: [SYS-001](#sys-001)
- Feature/Option: `FEAT-CORE` (Mandatory)
- Allocated to: Core library
- Verification: Runtime and constexpr core tests.
- Status: Proposed
- Rationale: Factorial behavior is allocated directly to the core subsystem.

<a id="sub-core-002"></a>
### SUB-CORE-002 - Provide generated version API

- Statement: The core subsystem shall expose the generated version string through its public headers and compiled library target.
- Pattern: Ubiquitous
- Parent: [SYS-002](#sys-002)
- Feature/Option: `FEAT-CORE` (Mandatory)
- Allocated to: Core library
- Verification: Core package-consumer compilation and runtime checks.
- Status: Proposed
- Rationale: Version exposure is allocated directly to the core subsystem.

<a id="sub-units-001"></a>
### SUB-UNITS-001 - Implement tagged quantities

- Statement: The units subsystem shall accept integral or floating-point representations other than `bool` and shall reject cross-tag operations.
- Pattern: Ubiquitous
- Parent: [SYS-003](#sys-003)
- Feature/Option: `FEAT-UNITS` (Mandatory)
- Allocated to: Units library
- Verification: Static assertions in the units test suite.
- Status: Proposed
- Rationale: Quantity type constraints belong to the units implementation.

<a id="sub-units-002"></a>
### SUB-UNITS-002 - Implement checked conversion results

- Statement: If conversion configuration or input is invalid, then the units subsystem shall return a defined conversion error.
- Pattern: Unwanted behaviour
- Parent: [SYS-004](#sys-004)
- Feature/Option: `FEAT-UNITS` (Mandatory)
- Allocated to: Units library
- Verification: Runtime unit conversion test cases.
- Status: Proposed
- Rationale: Conversion implementations own range and configuration validation.

<a id="sub-context-001"></a>
### SUB-CONTEXT-001 - Separate context types

- Statement: The execution-context subsystem shall make ISR and thread context types independently constructible only through their entry wrappers.
- Pattern: Ubiquitous
- Parent: [SYS-005](#sys-005)
- Feature/Option: `FEAT-CONTEXT` (Mandatory)
- Allocated to: Execution-context library
- Verification: Compile-time tests for constructibility and conversion and runtime entry-wrapper tests.
- Status: Proposed
- Rationale: Constructors and conversions enforce the context boundary.

<a id="sub-storage-001"></a>
### SUB-STORAGE-001 - Validate record layouts

- Statement: The persistent-storage subsystem shall expose version and expected-size metadata only for accepted record layouts.
- Pattern: Ubiquitous
- Parent: [SYS-006](#sys-006)
- Feature/Option: `FEAT-STORAGE` (Mandatory)
- Allocated to: Persistent-storage library
- Verification: Compile-time layout assertions.
- Status: Proposed
- Rationale: Layout metadata is derived from a constrained record type.

<a id="sub-storage-002"></a>
### SUB-STORAGE-002 - Resolve migrations by type

- Statement: While the old and new types satisfy `Migratable`, the persistent-storage subsystem shall call the migration function.
- Pattern: State-driven
- Parent: [SYS-007](#sys-007)
- Feature/Option: `FEAT-STORAGE` (Mandatory)
- Allocated to: Persistent-storage library
- Verification: Migration static assertions and runtime migration test.
- Status: Proposed
- Rationale: Migration resolution and invocation are implemented in the storage API.

<a id="sub-budget-001"></a>
### SUB-BUDGET-001 - Calculate totals safely

- Statement: If each cumulative size fits in `size_t`, then the resource-budget subsystem shall compute the stack and block totals.
- Pattern: Unwanted behaviour
- Parent: [SYS-008](#sys-008)
- Feature/Option: `FEAT-BUDGET` (Mandatory)
- Allocated to: Resource-budget library
- Verification: Compile-time overflow static assertions.
- Status: Proposed
- Rationale: Safe accumulation is the implementation responsibility of the resource-budget subsystem.

<a id="sub-budget-002"></a>
### SUB-BUDGET-002 - Allocate task stack arrays

- Statement: The resource-budget subsystem shall allocate each task stack as an aligned byte array with the task's declared stack quantity.
- Pattern: Ubiquitous
- Parent: [SYS-009](#sys-009)
- Feature/Option: `FEAT-BUDGET` (Mandatory)
- Allocated to: Resource-budget library
- Verification: Package-consumer size and alignment assertions.
- Status: Proposed
- Rationale: `TaskStorage` is the allocation implementation for declared task requirements.

<a id="sub-config-001"></a>
### SUB-CONFIG-001 - Enforce builder state and baud validity

- Statement: The validated-configuration subsystem shall expose `build` only after baud and pin are set and shall reject zero baud.
- Pattern: Complex
- Parent: [SYS-010](#sys-010)
- Feature/Option: `FEAT-CONFIG` (Mandatory)
- Allocated to: Validated-configuration library
- Verification: Compile-time builder constraints and runtime value test.
- Status: Proposed
- Rationale: Template states track field presence and `build` performs baud validation.

<a id="sub-packaging-001"></a>
### SUB-PACKAGING-001 - Export CMake targets

- Statement: The packaging subsystem shall export host library targets under the `myproject::` namespace and make public headers available to package consumers.
- Pattern: Ubiquitous
- Parent: [SYS-011](#sys-011)
- Feature/Option: `FEAT-PACKAGING` (Mandatory)
- Allocated to: CMake packaging
- Verification: Package-consumer configure/build/test checks.
- Status: Proposed
- Rationale: CMake target aliases and package exports provide the integration boundary.

<a id="sub-embedded-001"></a>
### SUB-EMBEDDED-001 - Build optional Cortex-M4 example

- Statement: Where the embedded toolchain feature is included, the embedded subsystem shall build the Cortex-M4 example instead of the normal host library targets.
- Pattern: Optional feature
- Parent: [SYS-012](#sys-012)
- Feature/Option: `FEAT-EMBEDDED` (Optional)
- Allocated to: Embedded example
- Verification: Cross-preset inspection and cross-build demonstration.
- Status: Proposed
- Rationale: The source CMake entry point changes behavior for cross-compiling builds.

<a id="sub-slint-001"></a>
### SUB-SLINT-001 - Build optional Slint UI

- Statement: Where the Slint feature is included, the Slint subsystem shall add and build the Slint example target.
- Pattern: Optional feature
- Parent: [SYS-013](#sys-013)
- Feature/Option: `FEAT-SLINT` (Optional)
- Allocated to: Slint example
- Verification: Option wiring inspection and enabled Slint configure/build.
- Status: Deprecated
- Rationale: The Slint subsystem and example target have been removed.

<a id="sub-slint-removal-001"></a>
### SUB-SLINT-REMOVAL-001 - Remove all active Slint integration

- Statement: If active Slint integration is found, then the repository build, dependency, source, CI, documentation, and requirements surfaces shall remove it and retain only deprecated traceability history.
- Pattern: Unwanted behaviour
- Parent: [SYS-015](#sys-015)
- Feature/Option: `FEAT-SLINT-REMOVAL` (Mandatory)
- Allocated to: Repository integration surfaces
- Verification: Inspect active references and run the pre-commit suite.
- Status: Approved
- Rationale: Completing the removal requires coherent cleanup across every repository surface.

<a id="sub-typesafe-001"></a>
### SUB-TYPESAFE-001 - Implement mandatory type-safety helper modules

- Statement: The type-safety subsystem shall implement and export the deadline, typed-flags, strong-value, state-machine, and hardware modules for host consumers.
- Pattern: Ubiquitous
- Parent: [SYS-014](#sys-014)
- Feature/Option: `FEAT-TYPESAFE` (Mandatory)
- Allocated to: Deadline, typed-flags, strong-value, state-machine, and hardware modules
- Verification: Build and run `type_safe_helpers_tests.cpp`, the type-safe helpers example, and the package-consumer executable.
- Status: Approved
- Rationale: Header-only modules can be tested independently while sharing the repository's CMake package integration.

## Traceability

### System-to-Subsystem Requirements Overview

| System Requirement | Subsystem Requirements |
| --- | --- |
| [SYS-001](#sys-001) | [SUB-CORE-001](#sub-core-001) |
| [SYS-002](#sys-002) | [SUB-CORE-002](#sub-core-002) |
| [SYS-003](#sys-003) | [SUB-UNITS-001](#sub-units-001) |
| [SYS-004](#sys-004) | [SUB-UNITS-002](#sub-units-002) |
| [SYS-005](#sys-005) | [SUB-CONTEXT-001](#sub-context-001) |
| [SYS-006](#sys-006) | [SUB-STORAGE-001](#sub-storage-001) |
| [SYS-007](#sys-007) | [SUB-STORAGE-002](#sub-storage-002) |
| [SYS-008](#sys-008) | [SUB-BUDGET-001](#sub-budget-001) |
| [SYS-009](#sys-009) | [SUB-BUDGET-002](#sub-budget-002) |
| [SYS-010](#sys-010) | [SUB-CONFIG-001](#sub-config-001) |
| [SYS-011](#sys-011) | [SUB-PACKAGING-001](#sub-packaging-001) |
| [SYS-012](#sys-012) | [SUB-EMBEDDED-001](#sub-embedded-001) |
| [SYS-013](#sys-013) | [SUB-SLINT-001](#sub-slint-001) |
| [SYS-014](#sys-014) | [SUB-TYPESAFE-001](#sub-typesafe-001) |
| [SYS-015](#sys-015) | [SUB-SLINT-REMOVAL-001](#sub-slint-removal-001) |

### Parent-Child Traceability

| Parent ID | Child IDs | Coverage or allocation note |
| --- | --- | --- |
| [STK-001](#stk-001) | [SYS-001](#sys-001), [SYS-002](#sys-002) | Covers core utility behavior and version exposure. |
| [STK-002](#stk-002) | [SYS-003](#sys-003), [SYS-004](#sys-004) | Covers type separation and conversion errors. |
| [STK-003](#stk-003) | [SYS-005](#sys-005) | Allocates context entry behavior to the context subsystem. |
| [STK-004](#stk-004) | [SYS-006](#sys-006), [SYS-007](#sys-007) | Covers layout validation and migration. |
| [STK-005](#stk-005) | [SYS-008](#sys-008), [SYS-009](#sys-009) | Covers safe totals and storage allocation. |
| [STK-006](#stk-006) | [SYS-010](#sys-010) | Allocates complete and valid configuration construction. |
| [STK-007](#stk-007) | [SYS-011](#sys-011) | Allocates consumer integration to CMake packaging. |
| [STK-008](#stk-008) | [SYS-012](#sys-012) | Allocates the optional embedded selection path. |
| [STK-009](#stk-009) | [SYS-013](#sys-013) | Allocates the optional Slint selection path. |
| [STK-010](#stk-010) | [SYS-014](#sys-014) | Covers the reusable embedded type-safety helper feature. |
| [STK-011](#stk-011) | [SYS-015](#sys-015) | Covers complete removal of the Slint example surface. |
| [SYS-001](#sys-001) | [SUB-CORE-001](#sub-core-001) | Factorial behavior is implemented in the core subsystem. |
| [SYS-002](#sys-002) | [SUB-CORE-002](#sub-core-002) | Version behavior is implemented in the core subsystem. |
| [SYS-003](#sys-003) | [SUB-UNITS-001](#sub-units-001) | Quantity constraints are allocated to the units implementation. |
| [SYS-004](#sys-004) | [SUB-UNITS-002](#sub-units-002) | Conversion validation is allocated to units conversion implementations. |
| [SYS-005](#sys-005) | [SUB-CONTEXT-001](#sub-context-001) | Entry behavior is allocated to the execution-context subsystem. |
| [SYS-006](#sys-006) | [SUB-STORAGE-001](#sub-storage-001) | Layout validation is allocated to persistent storage. |
| [SYS-007](#sys-007) | [SUB-STORAGE-002](#sub-storage-002) | Migration resolution is allocated to persistent storage. |
| [SYS-008](#sys-008) | [SUB-BUDGET-001](#sub-budget-001) | Safe accumulation is allocated to the resource-budget subsystem. |
| [SYS-009](#sys-009) | [SUB-BUDGET-002](#sub-budget-002) | Storage allocation is allocated to the resource-budget subsystem. |
| [SYS-010](#sys-010) | [SUB-CONFIG-001](#sub-config-001) | Builder state and validation are allocated to validated configuration. |
| [SYS-011](#sys-011) | [SUB-PACKAGING-001](#sub-packaging-001) | Target export is allocated to CMake packaging. |
| [SYS-012](#sys-012) | [SUB-EMBEDDED-001](#sub-embedded-001) | Cross-build selection is allocated to the embedded subsystem. |
| [SYS-013](#sys-013) | [SUB-SLINT-001](#sub-slint-001) | Optional UI selection is allocated to the Slint subsystem. |
| [SYS-014](#sys-014) | [SUB-TYPESAFE-001](#sub-typesafe-001) | Helper modules are allocated to the type-safety subsystem. |
| [SYS-015](#sys-015) | [SUB-SLINT-REMOVAL-001](#sub-slint-removal-001) | Repository-wide Slint cleanup is allocated to the removal subsystem. |

### System Verification Traceability

| System Requirement | Subsystem Requirements | Related Tests |
| --- | --- | --- |
| [SYS-001](#sys-001) | [SUB-CORE-001](#sub-core-001) | [core_tests.cpp](../test/catch2/core_tests.cpp) |
| [SYS-002](#sys-002) | [SUB-CORE-002](#sub-core-002) | [core_tests.cpp](../test/catch2/core_tests.cpp), [core_only.cpp](../test/package_consumer/core_only.cpp) |
| [SYS-003](#sys-003) | [SUB-UNITS-001](#sub-units-001) | [units_tests.cpp](../test/catch2/units_tests.cpp) |
| [SYS-004](#sys-004) | [SUB-UNITS-002](#sub-units-002) | [units_tests.cpp](../test/catch2/units_tests.cpp) |
| [SYS-005](#sys-005) | [SUB-CONTEXT-001](#sub-context-001) | [execution_context_tests.cpp](../test/catch2/execution_context_tests.cpp), [execution_context.cpp](../test/package_consumer/execution_context.cpp) |
| [SYS-006](#sys-006) | [SUB-STORAGE-001](#sub-storage-001) | [persistent_storage_tests.cpp](../test/catch2/persistent_storage_tests.cpp), [persistent_storage.cpp](../test/package_consumer/persistent_storage.cpp) |
| [SYS-007](#sys-007) | [SUB-STORAGE-002](#sub-storage-002) | [persistent_storage_tests.cpp](../test/catch2/persistent_storage_tests.cpp) |
| [SYS-008](#sys-008) | [SUB-BUDGET-001](#sub-budget-001) | [resource_budget.cpp](../test/package_consumer/resource_budget.cpp) |
| [SYS-009](#sys-009) | [SUB-BUDGET-002](#sub-budget-002) | [resource_budget.cpp](../test/package_consumer/resource_budget.cpp), [resource_budget main example](../examples/resource_budget/main.cpp) |
| [SYS-010](#sys-010) | [SUB-CONFIG-001](#sub-config-001) | [validated_configuration_tests.cpp](../test/catch2/validated_configuration_tests.cpp), [validated_configuration.cpp](../test/package_consumer/validated_configuration.cpp) |
| [SYS-011](#sys-011) | [SUB-PACKAGING-001](#sub-packaging-001) | [package consumer CMake](../test/package_consumer/CMakeLists.txt) |
| [SYS-012](#sys-012) | [SUB-EMBEDDED-001](#sub-embedded-001) | No related tests; verify by inspection and the ARM cross-build preset. |
| [SYS-013](#sys-013) | [SUB-SLINT-001](#sub-slint-001) | No related tests; verify by inspection and an enabled Slint configure/build. |
| [SYS-014](#sys-014) | [SUB-TYPESAFE-001](#sub-typesafe-001) | [type_safe_helpers_tests.cpp](../test/catch2/type_safe_helpers_tests.cpp), [type_safe_helpers.cpp](../test/package_consumer/type_safe_helpers.cpp), [type_safe_helpers main example](../examples/type_safe_helpers/main.cpp) |
| [SYS-015](#sys-015) | [SUB-SLINT-REMOVAL-001](#sub-slint-removal-001) | No related tests; verify by repository-wide inspection and the pre-commit suite. |

## Open Questions

| Question ID | Question / TBD | Affected requirement IDs | Owner | Resolution |
| --- | --- | --- | --- | --- |
| `TBD-001` | Who owns approval and final scope for these implementation-derived requirements? | [STK-001](#stk-001) through [STK-009](#stk-009) | TBD | Open |
| `TBD-002` | Is the `FEAT-UNITS` feature mandatory in all supported host builds, or should individual conversion headers remain independently selectable? | [SYS-003](#sys-003), [SYS-004](#sys-004) | TBD | Open |
| `TBD-003` | Are there additional embedded platforms or acceptance limits beyond Cortex-M4 for `FEAT-EMBEDDED`? | [SYS-012](#sys-012) | TBD | Open |
