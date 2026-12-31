# TypeSafeHelperExamples

TypeSafeHelperExamples is a C++ repository demonstrating CMake packaging and
type-safe helpers. It contains a compiled core library, header-only helper
libraries, host examples, tests, and build/analysis presets.

The repository's existing CMake project and C++ identifiers remain
`myproject`. Host builds expose the CMake package `myproject` and the targets
`myproject::core`, `myproject::units`, `myproject::execution_context`,
`myproject::resource_budget`, `myproject::persistent_storage`, and
`myproject::validated_configuration`, `myproject::deadline`,
`myproject::typed_flags`, `myproject::strong`, `myproject::state_machine`,
and `myproject::hardware`.
Cross-compiling ARM builds use a separate embedded example path and do not
build or install these host library targets.

## Physical Units

The units library is available through
`<myproject/units.hpp>` and provides the C++ namespace
`myproject::units`. This header includes the built-in definitions from
`<myproject/units/definitions.hpp>`, which also includes
`<myproject/units/core.hpp>`. Include the core header alone for the quantity
and converter templates without the built-in unit definitions.

Individual headers under `<myproject/units/>` are `adc.hpp`, `current.hpp`,
`duration.hpp`, `pwm.hpp`, `sensor.hpp`, `temperature.hpp`, `time.hpp`,
`timer.hpp`, and `voltage.hpp`. Include the header for each conversion used;
each includes its required unit dependencies.

Its main types are:

- `Quantity<Tag, Rep>` for distinct, non-converting quantities with an integral
  representation other than `bool`, or a floating-point representation.
- `conversion::QuantityConversion<Source, Tag>` for registering conversions on
  a quantity.
- `conversion::Converter<From, To, Forward, Reverse, Error>` for storing two
  conversion callables; `Error` defaults to `ConversionError`.
- `AdcCount` and `Millivolt` for unsigned 32-bit ADC counts and millivolts.
- `adc::makeConverter` for a linear converter configured with an ADC maximum
  count and reference voltage.
- `timer::makeConverter` for timer ticks and microseconds.
- `pwm::makeConverter` for PWM counts and duty-cycle basis points.
- `sensor::makeConverter` for millivolts and signed milliamps.
- `temperature::makeConverter` for Celsius and Fahrenheit.
- `duration::makeConverter` for milliseconds and microseconds.
- `ConversionError` values for invalid configuration or input and
  out-of-range results.

`Quantity` supports addition, subtraction, and comparison within the same
tag/representation type. Multiplication and division accept a numeric scalar
other than `bool`; multiplication also accepts the scalar on the left. Their
result keeps the tag and uses the representation produced by the C++ arithmetic
expression, including integral promotions. Quantities do not implicitly convert
to each other or from their representation.

Quantity types are declared under `adc`, `voltage`, `time`, `pwm`, `current`,
and `temperature`. The original names remain as aliases, and conversions are
unchanged. Quantity tags are declared in those domain namespaces; their former
names remain aliases. The tag type identities have changed, so rebuild
consumers that used the earlier definitions. Code that forward-declares tags
must use their domain namespaces.

Integral quantities also support `&`, `|`, `^`, and `~` on the same quantity
type, plus `<<` and `>>` with integral shift counts. These operators preserve
the quantity representation. All operations use native C++ arithmetic and
conversion rules: signed overflow, integer division by zero, and invalid shift
counts are undefined. Floating-point comparisons with NaN are unordered.

Plain quantities select registered conversions with `conv(tag, config...)`.
Device-specific configuration is passed per call; no converter is stored in
the quantity. For example, the same millivolt value can produce ADC counts or
volts:

```cpp
using myproject::units::ToAdc;
using myproject::units::ToVolts;
using myproject::units::adc::Count;
using myproject::units::voltage::Millivolt;

constexpr Millivolt READING{1650};
constexpr myproject::units::adc::Config CONFIG{Count{4095}, Millivolt{3300}};
constexpr auto COUNT = READING.conv(ToAdc{}, CONFIG);
constexpr auto VOLTAGE = READING.conv(ToVolts{});
static_assert(COUNT && COUNT->value() == 2047);
static_assert(VOLTAGE && VOLTAGE->value() == 1.65);
```

The registered mappings are:

| Source | Tag | Configuration |
|---|---|---|
| `Millivolt` | `ToAdc` | `adc::Config` |
| `AdcCount` | `ToMillivolts` | `adc::Config` |
| `Millivolt` | `ToVolts` | None |
| `Millivolt` | `ToMilliamps` | `sensor::Config` |
| `Milliampere` | `ToMillivolts` | `sensor::Config` |
| `TimerTick` | `ToMicroseconds` | `timer::Config` |
| `Microsecond` | `ToTicks` | `timer::Config` |
| `PwmCount` | `ToDutyCycle` | `pwm::Config` |
| `DutyCycle` | `ToPwmCounts` | `pwm::Config` |
| `Celsius` | `ToFahrenheit` | None |
| `Fahrenheit` | `ToCelsius` | None |
| `Millisecond` | `ToMicroseconds` | None |
| `Microsecond` | `ToMilliseconds` | None |

Unsupported mappings or configuration types are rejected at compile time.
Applications can register additional mappings by specializing
`conversion::QuantityConversion` for a source type and an empty conversion tag,
with a static `convert` function. Millivolts-to-volts is one-way; it uses
`double` and may round.

Specializations can inherit `conversion::ForwardConversion<factory>` or
`conversion::ReverseConversion<factory>` to reuse a converter's forward or
reverse operation. The adapters pass any conversion arguments to the factory.
`conversion::DirectConversion<function>` adapts a one-way callable instead.
Built-in registrations and their factory adapters are implementation details.
Code using the former units-namespace names for these conversion APIs must
update its qualifiers. Quantity types, destination tags, and configurations
remain in their existing namespaces.

A converter stores its callables by value. They must be callable on a const
object and return `std::expected` with the corresponding destination type and
the selected error type. Captures such as ADC configuration belong in those
callables; the converter does not choose rounding or range policies.

Quantities also provide `convertForward` and `convertReverse` methods. Pass the
appropriate converter to each call; the methods return its result unchanged.
Different converters can be used with the same quantity without storing their
configuration in it.

```cpp
using myproject::units::AdcCount;
using myproject::units::Millivolt;

constexpr auto ADC = myproject::units::adc::makeConverter(AdcCount{4095}, Millivolt{3300});
constexpr auto VOLTAGE = AdcCount{2048}.convertForward(ADC);
static_assert(VOLTAGE && VOLTAGE->value() == 1650);
constexpr auto COUNT = VOLTAGE->convertReverse(ADC);
static_assert(COUNT && COUNT->value() == 2047);
```

Pass a different configuration for each device using the same conversion tag:

```cpp
using myproject::units::Milliampere;
using myproject::units::Millivolt;
using myproject::units::ToMilliamps;

constexpr myproject::units::sensor::Config SENSOR_A{Millivolt{1650}, 2, 1};
constexpr myproject::units::sensor::Config SENSOR_B{Millivolt{1600}, 1, 1};
constexpr Millivolt READING{1650};
static_assert(READING.conv(ToMilliamps{}, SENSOR_A) == Milliampere{0});
static_assert(READING.conv(ToMilliamps{}, SENSOR_B) == Milliampere{50});
```

The ADC converter uses 64-bit intermediate arithmetic and rounds down.
Both directions reject a zero ADC maximum and out-of-range values. The reverse
conversion also rejects a zero reference voltage; the forward conversion permits it and
returns zero. Round trips can lose precision. These helpers model a linear
scale; they do not configure an ADC or perform hardware calibration.

The timer converter takes its frequency in ticks per second. The PWM
converter maps its configured maximum count to 10,000 basis points (100%).
The sensor converter takes a voltage offset and a positive rational gain:
milliamps equal `(millivolts - offset) * numerator / denominator`.
The reverse conversion divides the signed current before adding the offset.

Timer ticks, durations, PWM counts, and basis points use unsigned 32-bit
values. Milliamps use signed 32-bit values; Celsius and Fahrenheit use
`double`. Integer conversions truncate toward zero and return an error if
the result is out of range. Temperature conversion rejects NaN and infinity
and does not check absolute zero. Round trips may lose precision.

Link to the units target in a downstream CMake project:

```cmake
find_package(myproject CONFIG REQUIRED)
target_link_libraries(your_target PRIVATE myproject::units)
```

The target requires C++23. The host default C++ standard is C++20, and it can
be changed with `-DCXX_STANDARD=<standard>`. The core target independently
requires C++17.

## Time And Deadlines

Include `<myproject/deadline.hpp>` and link `myproject::deadline`. A tick and
duration carry a clock tag, so values from different clocks cannot be mixed.
Arithmetic wraps with the counter representation and deadline comparisons use
the half-range rule:

```cpp
struct SysTickClock {};
using SysTick = myproject::deadline::Tick<SysTickClock>;
using SysDuration = myproject::deadline::Duration<SysTickClock>;

constexpr SysTick now{16};
constexpr SysTick deadline{0xfffffff0u};
static_assert(now.reached(deadline));
static_assert((now + SysDuration{32}).value() == 48);
```

## Typed Flags

Include `<myproject/typed_flags.hpp>` and link `myproject::typed_flags`.
`Flags<Enum, Storage>` keeps enum values in one domain and supports typed
combination, removal, intersection, and queries:

```cpp
enum class UartError : std::uint32_t { parity = 1, overrun = 2 };
using UartErrors = myproject::typed_flags::Flags<UartError>;

constexpr UartErrors errors =
    UartErrors{UartError::parity} | UartError::overrun;
static_assert(errors.has(UartError::overrun));
```

## Strong Values

Include `<myproject/strong.hpp>` and link `myproject::strong`. A strong value
accepts only the exact underlying type, so implicit narrowing or type mixing
does not occur:

```cpp
struct ChannelTag {};
using Channel = myproject::strong::Strong<int, ChannelTag>;

constexpr Channel channel{2};
static_assert(channel.get() == 2);
// Channel{2.0}; // error: double is not int
```

## Checked State Machines

Include `<myproject/state_machine.hpp>` and link `myproject::state_machine`.
Transition tables can be checked for one row per state/event pair and for
reachability from an initial state:

```cpp
enum class State { idle, busy };
enum class Event { start, done };
using Row = myproject::state_machine::Transition<State, Event>;

constexpr std::array<Row, 4> table{
    Row{State::idle, Event::start, State::busy},
    Row{State::idle, Event::done, State::idle},
    Row{State::busy, Event::start, State::busy},
    Row{State::busy, Event::done, State::idle},
};

static_assert(myproject::state_machine::complete<State, Event, 2, 2>(table));
static_assert(myproject::state_machine::reachable<State, Event, 2>(State::idle, table));
```

## Testable Hardware Access

Include `<myproject/hardware.hpp>` and link `myproject::hardware`. The header
provides concepts for output pins, input pins, SPI, I2C, and DMA buffers plus
mock implementations for host tests:

```cpp
template<myproject::hardware::OutputPin P>
void ledOn(P &pin) {
    pin.set(true);
}

myproject::hardware::MockOutputPin led;
ledOn(led);
```

## Execution Context Tokens

Include `<myproject/execution_context.hpp>` and link the C++17 header-only
target:

```cmake
find_package(myproject CONFIG REQUIRED)
target_link_libraries(your_target PRIVATE myproject::execution_context)
```

Give context-sensitive operations an `IsrContext` or `ThreadContext` parameter.
The entry wrappers construct the corresponding token and pass it to the handler:

```cpp
#include <myproject/execution_context.hpp>

using myproject::execution_context::IsrContext;
using myproject::execution_context::ThreadContext;

void onUart(IsrContext context);
void worker(ThreadContext context);

auto* vectorEntry = &myproject::execution_context::isrEntry<onUart>;
auto* taskEntry = &myproject::execution_context::threadEntry<worker>;
```

The ISR wrapper has signature `void()` and the thread wrapper has signature
`void(void*)`; the latter ignores its argument. Both require a non-null handler.
Use platform-specific adapters when an interrupt or RTOS entry point requires
another signature, calling convention, or attributes.

Tokens prevent accidental mixing of the two parameter types, not misuse of
the actual execution context. Anyone can call an entry wrapper, and tokens can
be copied and retained. The API does not detect interrupts, enforce token
lifetime, or make an operation non-blocking or thread-safe. The queue in
`examples/execution_context/main.cpp` is a stub, not an ISR-safe queue.

## Resource Budgets

Include `<myproject/resource_budget.hpp>` and link the C++23 header-only target:

```cmake
find_package(myproject CONFIG REQUIRED)
target_link_libraries(your_target PRIVATE myproject::resource_budget)
```

Declare each task's stack size in bytes and its pool block count. The system
totals use distinct units and reject overflow at compile time:

```cpp
#include <myproject/resource_budget.hpp>

namespace budget = myproject::resource_budget;

struct Sensor {
    static constexpr budget::Bytes STACK{1024};
    static constexpr budget::Blocks BLOCKS{4};
};
struct Comms {
    static constexpr budget::Bytes STACK{2048};
    static constexpr budget::Blocks BLOCKS{8};
};

using App = budget::System<Sensor, Comms>;
static_assert(App::STACK <= budget::Bytes{8 * 1024}, "RAM budget exceeded");
static_assert(App::BLOCKS <= budget::Blocks{16}, "pool too small");

budget::TaskStorage<Sensor> sensorMemory;
budget::TaskStorage<Comms> commsMemory;
```

Each storage object contains a byte array sized from its task's declaration
and aligned to at least eight bytes. The stack total excludes alignment padding,
pool memory, and other RAM usage. The block total does not allocate a pool.
Connect the arrays to the target RTOS and verify its alignment requirements.
Measure actual stack use separately, such as with compiler stack-usage reports
or watermarking. These declarations do not prove that the configured budget is
adequate for the hardware or that each task stays within its stack.

## Persistent Storage Layouts

Include `<myproject/persistent_storage.hpp>` and link the C++20 header-only
target:

```cmake
find_package(myproject CONFIG REQUIRED)
target_link_libraries(your_target PRIVATE myproject::persistent_storage)
```

Declare each record and its expected version and size. Define `migrate` in the
old record's namespace so argument-dependent lookup finds it:

```cpp
#include <cstdint>
#include <myproject/persistent_storage.hpp>

namespace storage = myproject::persistent_storage;

struct ConfigV1 { std::uint32_t m_baud; };
struct ConfigV2 { std::uint32_t m_baud; std::uint32_t m_timeoutMs; };
using LayoutV1 = storage::VersionedLayout<ConfigV1, 1, 4>;
using LayoutV2 = storage::VersionedLayout<ConfigV2, 2, 8>;

constexpr ConfigV2 migrate(ConfigV1 config) { return {config.m_baud, 100}; }
static_assert(LayoutV1::SIZE == 4 && LayoutV2::SIZE == 8);
static_assert(storage::Migratable<LayoutV1::Data, LayoutV2::Data>);
constexpr auto CONFIG = storage::migrateRecord<LayoutV2::Data>(ConfigV1{9600});
```

The layout requires a standard-layout, trivially copyable record of the
specified size. `migrateRecord` rejects a missing migration or one returning a
different type at compile time. Version numbers are metadata; callers must
store and interpret them and select the correct migration themselves.
Size checks do not define byte order, member offsets, padding contents, or a
portable on-disk encoding. This helper does not serialize, validate, read, or
write records. Define an explicit storage format for data shared across
platforms or compiler configurations.

## Validated Configuration

Include `<myproject/validated_configuration.hpp>` and link the C++20
header-only target:

```cmake
find_package(myproject CONFIG REQUIRED)
target_link_libraries(your_target PRIVATE myproject::validated_configuration)
```

```cpp
#include <myproject/validated_configuration.hpp>

constexpr auto CONFIG = myproject::validated_configuration::Builder<>{}
    .baud(115200)
    .pin(9)
    .build();
```

Set both fields in either order before calling `build`. The call must be
evaluated at compile time and rejects a zero baud rate. A later setter replaces
the previous value. Pin numbers are not validated against hardware.

## Example

The `physical_units_example` executable demonstrates converting an ADC sample
to millivolts and back with per-call configuration. Its source is
`examples/physical_units/main.cpp`, and it links `myproject::units`.

Additional `Quantity::conv` examples in `src/main.cpp` demonstrate ADC,
millivolt, and volt conversions alongside timer, PWM, current-sensor,
temperature, and duration conversions. They check conversion results and pass
configuration per call where needed. The root-level `src/main.cpp` is not
currently compiled by a CMake target; `physical_units_example` remains the
configured host example.

Configure and build the example with a host preset, for example:

```sh
cmake --preset unixlike-gcc-14-debug-minimal
cmake --build --preset build-unixlike-gcc-14-debug-minimal
```

`example.physical_units` is registered with CTest when testing is enabled in a
host build.

The `execution_context_example` executable demonstrates both entry wrappers
and context-specific queue operations. Its CTest smoke test is
`example.execution_context`.

The `resource_budget_example` executable checks task totals and creates their
stack storage. Its CTest smoke test is `example.resource_budget`.

The `persistent_storage_example` executable demonstrates versioned layouts
and a compile-time migration. Its CTest smoke test is
`example.persistent_storage`.

The `validated_configuration_example` executable builds a configuration at
compile time. Its CTest smoke test is `example.validated_configuration`.

The `pin_allocation_example` executable checks STM32F205VG board pin choices at
compile time. Its table covers USART1 TX and I2C1 SCL only, including alternate
function numbers. It comes from the
[modm-devices STM32F2 data](https://github.com/modm-io/modm-devices/blob/738aae292ec529205f63b7047fd464efdfa310fb/devices/stm32/stm32f2-05_07_15_17.xml)
for STM32F205VGT6. Verify assignments against the device datasheet before use.
To regenerate the table, download that XML file and run:

```powershell
python examples\pin_allocation\generate.py path\to\stm32f2.xml examples\pin_allocation\stm32f205vg.hpp
```

The example is included in host builds, and `example.pin_allocation` is
registered with CTest when testing is enabled. Its generator tests run with
`python -m unittest discover -s examples/pin_allocation -p "test_*.py"`.

## Tests

The test suite includes:

- Catch2 unit tests for the core library, units conversions, and context tokens.
- Catch2 constexpr and relaxed-constexpr configurations.
- CTest package installation and downstream consumer checks.
- Optional example smoke tests.
- Package consumer checks for classic CMake configuration and, with CMake
  4.3 or newer, CPS package metadata.
- Optional SBOM and instrumentation checks.

A normal host test run can use:

```sh
ctest --preset test-unixlike-gcc-14-debug-minimal
```

For a Windows MSVC host build:

```powershell
cmake --preset windows-2022-msvc-debug-minimal
cmake --build --preset build-windows-2022-msvc-debug-minimal
ctest --preset test-windows-2022-msvc-debug-minimal
```

Cross-compiling `gcc-arm-*` presets do not build or run the normal host tests
and do not install the host CMake package.

## Build Workflows

CMake 4.0.0 or newer is required. Conan 2 is the
default dependency workflow; the Conan recipe is named `typesafe-helper-examples`.
Presets ending in `-vcpkg` use vcpkg manifest mode and require `VCPKG_ROOT`.

The presets cover:

- GCC 14-16 and Clang 18-22 on Linux/macOS.
- MSVC 2019/2022, clang-cl, and MinGW on Windows.
- C++17, C++20, C++23, and C++26 selections.
- ARM Cortex-M4 GNU cross-builds.
- Optional sanitizers, coverage, static analysis, Doxygen, CPS/SBOM metadata,
  and CMake build instrumentation.

List the available configure presets from the repository root:

```sh
cmake --list-presets
```

Then match a configure preset with its build and test presets. Static-analysis
presets are build-only and do not provide test presets. The ARM cross-build
presets build the cross example; they do not run host tests or create the host
`myproject_core` target.

Use [BUILD.md](BUILD.md) for the complete configure, build, test, install,
formatting, coverage, and optional-validation commands.

## Project Customization

The project customizer can list available examples and generate a matching host
or ARM preset selection:

```powershell
python scripts/customize-project.py --list
python scripts/customize-project.py --examples slint --test-framework catch2
python scripts/customize-project.py --examples slint --test-framework catch2 --mode prune --dry-run
```

Configure mode writes `custom-selection` and `custom-selection-vcpkg` presets.
Prune mode is destructive and removes unselected source, test, and dependency
wiring after confirmation. Use `--dry-run` to inspect prune changes first.

## Optional Examples

Host builds can enable the Slint example with
`CPP_STARTER_USE_SLINT`. The physical-units, execution-context, resource-budget,
persistent-storage, validated-configuration, and pin-allocation examples are
always included in host source builds. The type-safe time, typed flags,
strong values, state-machine, and hardware-concept examples are also included
through the `type_safe_helpers_example` executable.
Cross-compiling builds replace the host source tree with the ARM example when
`CPP_STARTER_USE_EMBEDDED_TOOLCHAIN=ON`.

Other type-safety ideas are sketches in [EXAMPLES.md](EXAMPLES.md); they are
not all implemented as libraries.

## Package Installation

On a host build, the install/export step creates the `myproject` CMake package
with its classic config files under `<install-libdir>/cmake/myproject`. The
exported targets are `myproject::core`, `myproject::units`,
`myproject::execution_context`, `myproject::resource_budget`,
`myproject::persistent_storage`, `myproject::validated_configuration`,
`myproject::deadline`, `myproject::typed_flags`, `myproject::strong`,
`myproject::state_machine`, and `myproject::hardware`.

To install a build into its configured install tree:

```sh
cmake --install out/build/unixlike-gcc-14-debug-minimal
```

The package does not install from ARM cross-builds. Optional examples are also
not installed. CMake 4.3 or newer can additionally install CPS package metadata
and, with `ENABLE_SBOM=ON`, experimental SBOM output.

CTest validates package installation and downstream consumption of the classic
CMake config. CMake 4.3 or newer also validates CPS package lookup.

## Repository Layout

| Path | Purpose |
|---|---|
| `src/core/` | Compiled `myproject::core` library |
| `src/units/` | Header-only `myproject::units` library |
| `src/execution_context/` | Header-only `myproject::execution_context` library |
| `src/resource_budget/` | Header-only `myproject::resource_budget` library |
| `src/persistent_storage/` | Header-only `myproject::persistent_storage` library |
| `src/validated_configuration/` | Header-only `myproject::validated_configuration` library |
| `src/deadline/` | Header-only `myproject::deadline` library |
| `src/typed_flags/` | Header-only `myproject::typed_flags` library |
| `src/strong/` | Header-only `myproject::strong` library |
| `src/state_machine/` | Header-only `myproject::state_machine` library |
| `src/hardware/` | Header-only `myproject::hardware` library |
| `examples/physical_units/` | Physical-units executable |
| `examples/execution_context/` | Execution-context executable |
| `examples/resource_budget/` | Resource-budget executable |
| `examples/persistent_storage/` | Persistent-storage layout executable |
| `examples/validated_configuration/` | Validated-configuration executable |
| `examples/pin_allocation/` | Compile-time pin-allocation executable |
| `test/` | Catch2 and package-consumer tests |
| `cmake/` | CMake modules, presets, options, and toolchains |
| `docs/` | Dependency and maintained project documentation |
| `scripts/` | Repository helper scripts |
| `docker/` | Development environment definitions |

Build artifacts use `out/build/<preset>/`. Install trees use
`out/install/<preset>/`; `cmake-build-*` directories are IDE-local and are not
the canonical preset workflow.

## Further Reading

- [Build, test, and analysis workflow](BUILD.md)
- [Documentation index](docs/README.md)
- [Dependency managers](docs/dependencies/README.md)
- [Conan setup](docs/dependencies/conan.md)
- [vcpkg setup](docs/dependencies/vcpkg.md)
- [Project guidance](AGENTS.md)
- [Release history](CHANGELOG.md)
