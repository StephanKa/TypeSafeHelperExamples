# Type safety ideas for embedded C++20/23

The examples are sketches. Hardware access is stubbed, and chip data is illustrative: check it against your reference manual.

## 1. Physical units

Give each quantity its own type, so ticks, ADC counts and millivolts can't be mixed.

```cpp
#include <compare>
#include <cstdint>

template<class Tag>
struct Quantity {
    std::int32_t value;
    friend constexpr Quantity operator+(Quantity a, Quantity b) { return {a.value + b.value}; }
    constexpr auto operator<=>(const Quantity&) const = default;
};

using Millivolt = Quantity<struct MillivoltTag>;
using AdcCount  = Quantity<struct AdcTag>;

constexpr Millivolt to_mv(AdcCount c) { return {c.value * 3300 / 4095}; } // 12 bit

static_assert(to_mv(AdcCount{4095}) == Millivolt{3300});
// Millivolt{1} + AdcCount{1};   // error
```

## 2. Pin and peripheral allocation

Describe chip capabilities and board choices as data, and check one against the other. Generate the chip table from STM32_open_pin_data or modm-devices. DMA streams can be checked like pins.

```cpp
#include <algorithm>
#include <array>

enum class Signal { usart1_tx, i2c1_scl };
struct Pin { char port; int num; bool operator==(const Pin&) const = default; };
struct Use { Pin pin; Signal sig; };

constexpr std::array chip{ Use{{'A', 9}, Signal::usart1_tx}, Use{{'B', 6}, Signal::i2c1_scl} };
constexpr std::array board{ Use{{'A', 9}, Signal::usart1_tx}, Use{{'B', 6}, Signal::i2c1_scl} };

consteval bool valid() {
    for (std::size_t i = 0; i < board.size(); ++i) {
        const auto& u = board[i];
        if (std::ranges::none_of(chip, [&](const Use& c) { return c.pin == u.pin && c.sig == u.sig; }))
            return false; // invalid alternate function
        for (std::size_t j = i + 1; j < board.size(); ++j)
            if (board[j].pin == u.pin) return false; // double booked
    }
    return true;
}
static_assert(valid(), "invalid board description");
```

## 3. Clock tree

Search PLL settings at compile time. Limits below resemble an STM32F4; flash wait states and bus prescalers are left out.

```cpp
#include <cstdint>
#include <optional>

struct Pll { std::uint32_t m, n, p, q; };

consteval std::optional<Pll> solve(std::uint32_t hse, std::uint32_t sys, std::uint32_t usb) {
    for (std::uint32_t m = 2; m <= 63; ++m) {
        if (hse % m != 0 || hse / m < 1'000'000 || hse / m > 2'000'000) continue;
        for (std::uint32_t p = 2; p <= 8; p += 2) {
            const std::uint64_t vco = std::uint64_t{sys} * p;
            if (vco < 100'000'000 || vco > 432'000'000 || vco % (hse / m) != 0) continue;
            const std::uint32_t n = vco / (hse / m), q = vco / usb;
            if (n >= 50 && n <= 432 && vco % usb == 0 && q >= 2 && q <= 15)
                return Pll{m, n, p, q};
        }
    }
    return std::nullopt;
}

constexpr auto pll = solve(8'000'000, 168'000'000, 48'000'000);
static_assert(pll.has_value(), "no valid clock configuration");
```

## 4. Typestate drivers

Operations exist only in the states where they are valid. A moved-from object can still be reused by mistake.

```cpp
struct Unconfigured {};
struct Ready {};

template<class State>
struct Uart {
    Uart<Ready> configure(int /*baud*/) && requires __is_same(State, Unconfigured) { return {}; }
    void send(char) requires __is_same(State, Ready) {}
};

void demo() {
    Uart<Unconfigured> raw;
    auto uart = static_cast<Uart<Unconfigured>&&>(raw).configure(115200);
    uart.send('a');
    // raw.send('a');   // error
}
```

## 5. Execution context tokens

The sketch uses different token types to reject mismatched calls at compile time.
The implemented library and its limitations are described in the
[execution-context documentation](README.md#execution-context-tokens).
Public wrappers can be called from any context, and tokens can be copied, so
this pattern does not prove that a call actually runs in a thread or ISR.

```cpp
class IsrContext {
    IsrContext() {}
    template<void (*)(IsrContext)> friend void isr_entry();
};
class ThreadContext {
    ThreadContext() {}
    template<void (*)(ThreadContext)> friend void thread_entry(void*);
};

template<void (*H)(IsrContext)> void isr_entry() { H(IsrContext{}); }
template<void (*T)(ThreadContext)> void thread_entry(void*) { T(ThreadContext{}); }

struct Queue {
    void push(ThreadContext, int) {}                  // may block
    bool try_push(IsrContext, int) { return true; }   // never blocks
};
Queue q;

void on_uart(IsrContext c) { q.try_push(c, 1); /* q.push(c, 1); // error */ }
void worker(ThreadContext c) { q.push(c, 2); }

auto* vector_entry = &isr_entry<on_uart>;
auto* task_entry = &thread_entry<worker>;
```

## 6. Critical sections with priority ceiling

Data is reachable only through `lock`. The ceiling is the most urgent user (lowest number on Cortex-M). The user list is maintained by hand, and references can still leak out of the callback.

```cpp
#include <algorithm>

// Stub. On Cortex-M3 and up: save BASEPRI, write BASEPRI_MAX with
// (prio << (8 - __NVIC_PRIO_BITS)), restore in the destructor.
struct BasepriGuard { explicit BasepriGuard(unsigned) {} ~BasepriGuard() {} };

template<class T, unsigned... Users>
class Shared {
    T data{};
    static constexpr unsigned ceiling = std::min({Users...});
    static_assert(ceiling > 0, "BASEPRI cannot mask priority 0");
public:
    template<class F>
    auto lock(F&& f) {
        BasepriGuard guard{ceiling};
        return f(data);
    }
};

Shared<int, 6, 4> counter; // used by priorities 6 and 4
void tick() { counter.lock([](int& c) { ++c; }); }
```

## 7. DMA buffer ownership

The transfer takes the buffer and returns it only after completion. Real code also needs cache maintenance, and the destructor must abort or wait.

```cpp
#include <array>
#include <cstdint>
#include <utility>

struct Buffer {
    std::array<std::uint8_t, 64>* mem;
    explicit Buffer(std::array<std::uint8_t, 64>& m) : mem{&m} {}
    Buffer(Buffer&& o) noexcept : mem{std::exchange(o.mem, nullptr)} {}
    Buffer(const Buffer&) = delete;
};

class Transfer {
    Buffer buf;
public:
    explicit Transfer(Buffer b) : buf{std::move(b)} { /* start DMA */ }
    Buffer wait() && { /* wait for completion */ return std::move(buf); }
};

alignas(32) std::array<std::uint8_t, 64> storage;

void demo() {
    Buffer b{storage};
    Transfer t{std::move(b)};
    Buffer done = std::move(t).wait();
}
```

## 8. Address spaces

Encode the memory region in the pointer type. Correct tagging at creation is up to region-specific allocators or linker symbol checks.

```cpp
#include <cstddef>
#include <cstdint>

enum class Region { flash, dtcm, sram };
template<class T, Region R> struct Ptr { T* raw; };

template<class T, Region R>
    requires (R == Region::sram)
void start_dma(Ptr<T, R>, std::size_t) {}

std::uint8_t data[64];

void demo() {
    start_dma(Ptr<std::uint8_t, Region::sram>{data}, 64);
    // start_dma(Ptr<std::uint8_t, Region::dtcm>{data}, 64);   // error
}
```

## 9. Checked state machines

This idea is implemented by `myproject::state_machine`. It provides
compile-time completeness and reachability checks plus runtime transition lookup.

Verify the transition table at compile time: every state handles every event. For runtime behaviour, a library such as [Boost].SML is an alternative.

```cpp
#include <algorithm>
#include <array>

enum class S { idle, busy, count };
enum class E { start, done, count };
struct Row { S from; E on; S to; };

constexpr std::array table{
    Row{S::idle, E::start, S::busy}, Row{S::idle, E::done, S::idle},
    Row{S::busy, E::start, S::busy}, Row{S::busy, E::done, S::idle},
};

consteval bool complete() {
    for (int s = 0; s < int(S::count); ++s)
        for (int e = 0; e < int(E::count); ++e)
            if (std::ranges::count_if(table, [&](const Row& r) {
                    return r.from == S(s) && r.on == E(e); }) != 1)
                return false;
    return true;
}
static_assert(complete(), "missing or duplicate transition");
```

A reachability check can be added the same way, by walking the table from the initial state.

## 10. Resource budgets

Tasks declare stack bytes and pool block counts with distinct units. The library
checks the totals for overflow and sizes each stack array from its declaration.
It does not allocate the pool or measure actual stack usage.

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

Link `myproject::resource_budget` and see the [resource budget guide](README.md#resource-budgets)
for integration and measurement limits.

## 11. Time and deadlines

This idea is implemented by `myproject::deadline`. It separates clock domains
and provides wrap-safe tick arithmetic and deadline checks.

One tick type per clock source, with wrap-safe comparison. Valid while the two points are less than half the counter range apart.

```cpp
#include <cstdint>

template<class Clock>
struct Tick {
    std::uint32_t v;
    constexpr Tick operator+(std::uint32_t d) const { return {v + d}; }
    constexpr bool reached(Tick deadline) const {
        return static_cast<std::int32_t>(v - deadline.v) >= 0;
    }
};

using SysTickTime = Tick<struct SysTickClock>;
using RtcTime     = Tick<struct RtcClock>;

static_assert((SysTickTime{0xFFFFFFF0u} + 32).v == 16);
static_assert(SysTickTime{16}.reached(SysTickTime{0xFFFFFFF0u}));
// SysTickTime{1}.reached(RtcTime{1});   // error
```

## 12. Data trust levels

Only `verify` can create a `Verified` frame. The checksum is a placeholder for a real CRC or signature.

```cpp
#include <array>
#include <cstdint>
#include <optional>

struct Unverified { std::array<std::uint8_t, 4> bytes; };

class Verified {
    std::array<std::uint8_t, 4> bytes;
    explicit Verified(std::array<std::uint8_t, 4> b) : bytes{b} {}
public:
    static std::optional<Verified> verify(const Unverified& u) {
        if (std::uint8_t(u.bytes[0] + u.bytes[1] + u.bytes[2]) != u.bytes[3]) return std::nullopt;
        return Verified{u.bytes};
    }
};

void apply(const Verified&) {}

void receive(const Unverified& u) {
    if (auto v = Verified::verify(u)) apply(*v);
    // apply(u);   // error
}
```

## 13. Endianness and wire types

Wire data has to be converted explicitly before it can be used as a number.

```cpp
#include <array>
#include <cstdint>

struct BigEndianU32 {
    std::array<std::uint8_t, 4> b;
    constexpr std::uint32_t native() const {
        return std::uint32_t{b[0]} << 24 | std::uint32_t{b[1]} << 16 |
               std::uint32_t{b[2]} << 8 | b[3];
    }
};

static_assert(BigEndianU32{{0x12, 0x34, 0x56, 0x78}}.native() == 0x12345678u);
```

## 14. Coordinate frames

Vectors from different frames mix only through an explicit rotation.

```cpp
template<class Frame> struct Vec3 { float x, y, z; };
struct SensorFrame {};
struct BodyFrame {};

template<class From, class To>
struct Rotation {
    float m[3][3];
    constexpr Vec3<To> operator*(Vec3<From> v) const {
        return {m[0][0]*v.x + m[0][1]*v.y + m[0][2]*v.z,
                m[1][0]*v.x + m[1][1]*v.y + m[1][2]*v.z,
                m[2][0]*v.x + m[2][1]*v.y + m[2][2]*v.z};
    }
};

constexpr Rotation<SensorFrame, BodyFrame> mount{{{0,-1,0},{1,0,0},{0,0,1}}};
constexpr Vec3<BodyFrame> a = mount * Vec3<SensorFrame>{1, 0, 0};
static_assert(a.y == 1);
```

## 15. Power states

A guard keeps track of peripherals that block deep sleep. This check happens at runtime.

```cpp
inline int stop_blockers = 0; // needs protection if used from ISRs

class UartPower {
public:
    UartPower() { ++stop_blockers; /* enable clock */ }
    ~UartPower() { --stop_blockers; /* disable clock */ }
    UartPower(const UartPower&) = delete;
    void send(char) {}
};

bool enter_stop_mode() {
    if (stop_blockers != 0) return false;
    // WFI with deep sleep enabled
    return true;
}
```

## 16. Persistent storage layouts

Records are versioned, sizes are pinned, and a missing migration fails to compile.

```cpp
#include <cstdint>
#include <concepts>
#include <type_traits>

struct ConfigV1 { std::uint32_t baud; };
struct ConfigV2 { std::uint32_t baud; std::uint32_t timeout_ms; };
static_assert(sizeof(ConfigV1) == 4 && sizeof(ConfigV2) == 8);
static_assert(std::is_trivially_copyable_v<ConfigV2>);

constexpr ConfigV2 migrate(ConfigV1 c) { return {c.baud, 100}; }

template<class Old, class New>
concept Migratable = requires(Old o) { { migrate(o) } -> std::same_as<New>; };
static_assert(Migratable<ConfigV1, ConfigV2>);
```

## 17. Boot and firmware images

Only a validated image can be started. The checks and the jump are stubbed.

```cpp
#include <cstdint>
#include <optional>

class ValidatedImage {
    std::uintptr_t entry;
    explicit ValidatedImage(std::uintptr_t e) : entry{e} {}
public:
    static std::optional<ValidatedImage> check(std::uintptr_t addr, bool signature_ok) {
        if (!signature_ok) return std::nullopt;
        return ValidatedImage{addr};
    }
    std::uintptr_t address() const { return entry; }
};

void jump_to(const ValidatedImage&) { /* set VTOR and MSP, then branch */ }

void boot() {
    if (auto img = ValidatedImage::check(0x08020000, true)) jump_to(*img);
}
```

## 18. Init order

Drivers declare dependencies, and the order is computed at compile time. A cycle or a missing dependency fails the build.

```cpp
#include <array>
#include <cstddef>
#include <cstdint>

enum Id : std::size_t { uart, clocks, gpio, count };
// bit mask of dependencies, indexed by Id
constexpr std::array<std::uint32_t, count> deps{
    (1u << clocks) | (1u << gpio), 0u, 1u << clocks
};

consteval std::array<Id, count> init_order() {
    std::array<Id, count> order{};
    std::uint32_t done = 0;
    for (std::size_t n = 0; n < count; ++n) {
        std::size_t i = 0;
        while (i < count && ((done >> i & 1u) || (deps[i] & ~done))) ++i;
        if (i == count) throw "dependency cycle or missing driver";
        order[n] = Id(i);
        done |= 1u << i;
    }
    return order;
}

constexpr auto order = init_order();
static_assert(order[0] == clocks && order[1] == gpio && order[2] == uart);
```

## 19. Error handling

Each layer has its own error type, and conversion is explicit.

```cpp
#include <expected>

enum class BusError { nack, timeout };
enum class SensorError { not_present, bus_failure };

std::expected<int, BusError> bus_read() { return std::unexpected(BusError::nack); }

constexpr SensorError to_sensor(BusError e) {
    return e == BusError::nack ? SensorError::not_present : SensorError::bus_failure;
}

std::expected<int, SensorError> read_temperature() {
    return bus_read().transform_error(to_sensor);
}
```

## 20. Multicore ownership

Each mailbox has a fixed direction. Real hardware also needs cache handling and a shared memory section.

```cpp
#include <atomic>
#include <optional>

struct M7 {};
struct M4 {};
template<class Core> struct CoreToken {}; // create only in that core's startup code

template<class T, class From, class To>
class Mailbox {
    T slot{};
    std::atomic<bool> full{false};
public:
    bool send(CoreToken<From>, const T& v) {
        if (full.load(std::memory_order_acquire)) return false;
        slot = v;
        full.store(true, std::memory_order_release);
        return true;
    }
    std::optional<T> receive(CoreToken<To>) {
        if (!full.load(std::memory_order_acquire)) return std::nullopt;
        T v = slot;
        full.store(false, std::memory_order_release);
        return v;
    }
};

Mailbox<int, M7, M4> box;
void m7() { box.send(CoreToken<M7>{}, 1); }
void m4() { box.receive(CoreToken<M4>{}); }
```

## 21. Safe wrappers for int, float, bool

This idea is implemented by `myproject::strong`, which accepts only the exact
underlying type for a tagged value.

A tag makes each meaning its own type, and only the exact underlying type is accepted.

```cpp
#include <concepts>

template<class T, class Tag>
class Strong {
    T v;
public:
    template<std::same_as<T> U>
    constexpr explicit Strong(U x) : v{x} {}
    constexpr T get() const { return v; }
    constexpr bool operator==(const Strong&) const = default;
};

using Channel = Strong<int,   struct ChannelTag>;
using Gain    = Strong<float, struct GainTag>;
enum class Invert { no, yes };

void configure(Channel, Gain, Invert) {}
void demo() { configure(Channel{2}, Gain{1.5f}, Invert::yes); }
// Gain{1.5};   // error: double
```

## 22. Typed bit flags

This idea is implemented by `myproject::typed_flags`. Flags remain tied to
their enum domain and storage representation.

Only flags of the same domain can be combined.

```cpp
#include <cstdint>

template<class E>
struct Flags {
    std::uint32_t bits{};
    constexpr Flags() = default;
    constexpr Flags(E e) : bits{static_cast<std::uint32_t>(e)} {}
    friend constexpr Flags operator|(Flags a, Flags b) { a.bits |= b.bits; return a; }
    constexpr bool has(E e) const { return (bits & static_cast<std::uint32_t>(e)) != 0; }
};

enum class UartErr { parity = 1, overrun = 2 };
constexpr auto errs = Flags{UartErr::parity} | UartErr::overrun;
static_assert(errs.has(UartErr::overrun));
```

## 23. Validated configuration

The builder offers `build` only when all mandatory fields are set.

```cpp
#include <cstdint>

struct Config { std::uint32_t baud; int pin; };

template<bool HasBaud = false, bool HasPin = false>
struct Builder {
    Config c{};
    constexpr Builder<true, HasPin> baud(std::uint32_t b) const { return {{b, c.pin}}; }
    constexpr Builder<HasBaud, true> pin(int p) const { return {{c.baud, p}}; }
    consteval Config build() const requires (HasBaud && HasPin) {
        if (c.baud == 0) throw "baud must not be zero";
        return c;
    }
};

constexpr Config cfg = Builder<>{}.baud(115200).pin(9).build();
```

## 24. Secrets

No copying or comparison operator, constant-time check, wiped on destruction.

```cpp
#include <array>
#include <cstddef>
#include <cstdint>

class Secret {
    std::array<std::uint8_t, 16> key{};
public:
    Secret() = default;
    Secret(const Secret&) = delete;
    bool matches(const std::array<std::uint8_t, 16>& other) const {
        unsigned diff = 0;
        for (std::size_t i = 0; i < key.size(); ++i) diff |= key[i] ^ other[i];
        return diff == 0;
    }
    ~Secret() {
        volatile std::uint8_t* p = key.data();
        for (std::size_t i = 0; i < key.size(); ++i) p[i] = 0;
    }
};
```

## 25. Typed logging

The format string is checked at compile time. Only an ID and the raw value are sent. A real version needs collision checks and a host tool that extracts the strings.

```cpp
#include <cstdint>
#include <format>
#include <string_view>

consteval std::uint32_t fnv1a(std::string_view s) {
    std::uint32_t h = 2166136261u;
    for (char c : s) h = (h ^ static_cast<unsigned char>(c)) * 16777619u;
    return h;
}

struct LogFmt {
    std::uint32_t id;
    consteval LogFmt(const char* s) : id{fnv1a(s)} {
        std::string_view v{s};
        auto pos = v.find("{}");
        if (pos == v.npos || v.find("{}", pos + 2) != v.npos) throw "need exactly one {}";
    }
};

void transmit(std::uint32_t, std::int32_t) {}
void log(LogFmt f, std::int32_t value) { transmit(f.id, value); }

void demo() { log("temperature {}", 23); }
```

## 26. Generation-checked handles

A stale handle is detected at runtime after the slot has been reused.

```cpp
#include <array>
#include <cstdint>

template<class T> struct Handle { std::uint16_t index, gen; };

template<class T, int N>
class Pool {
    struct Slot { T value{}; std::uint16_t gen{}; };
    std::array<Slot, N> slots{};
public:
    Handle<T> handle(std::uint16_t i) const { return {i, slots.at(i).gen}; }
    void release(Handle<T> h) { if (get(h)) ++slots[h.index].gen; }
    T* get(Handle<T> h) {
        if (h.index >= N || slots[h.index].gen != h.gen) return nullptr;
        return &slots[h.index].value;
    }
};
```

## 27. Freshness

The value is accessible only after an age check.

```cpp
#include <cstdint>
#include <optional>

template<class T>
class Sample {
    T value;
    std::uint32_t stamp;
public:
    Sample(T v, std::uint32_t now) : value{v}, stamp{now} {}
    std::optional<T> fresh(std::uint32_t now, std::uint32_t max_age) const {
        if (now - stamp > max_age) return std::nullopt;
        return value;
    }
};
```

## 28. Command and response pairing

Each request type declares its reply type. The transport is stubbed.

```cpp
#include <concepts>

struct Temperature { int milli_c; };
struct ReadTemp { using Reply = Temperature; };

template<class Req>
concept Request = requires { typename Req::Reply; };

template<Request Req>
typename Req::Reply send(Req) { return {}; }

static_assert(std::same_as<decltype(send(ReadTemp{})), Temperature>);
```

## 29. Calibration stages

The control loop accepts only calibrated data. A filtered stage works the same way.

```cpp
struct Raw {};
struct Calibrated {};
template<class Stage> struct Value { float v; };

Value<Calibrated> calibrate(Value<Raw> r, float gain, float offset) {
    return {r.v * gain + offset};
}

void control(Value<Calibrated>) {}

void demo() {
    control(calibrate(Value<Raw>{1.0f}, 2.0f, 0.5f));
    // control(Value<Raw>{1.0f});   // error
}
```

## 30. Safety levels

Non-critical data crosses into critical code only through a check. This illustrates the idea and is no substitute for a safety process.

```cpp
#include <optional>

struct Qm {};
struct Safety {};
template<class Level> struct Speed { int rpm; };

std::optional<Speed<Safety>> qualify(Speed<Qm> s) {
    if (s.rpm < 0 || s.rpm > 6000) return std::nullopt;
    return Speed<Safety>{s.rpm};
}

void set_motor(Speed<Safety>) {}
```

## 31. Testable hardware access

This idea is implemented by `myproject::hardware`, including concepts and mock
implementations for GPIO, SPI, I2C, and DMA buffers.

Mock and real driver must satisfy the same concept.

```cpp
#include <concepts>

template<class G>
concept OutputPin = requires(G g, bool on) {
    { g.set(on) } -> std::same_as<void>;
};

struct MockPin { bool state{}; void set(bool on) { state = on; } };
static_assert(OutputPin<MockPin>);

template<OutputPin P> void led_on(P& pin) { pin.set(true); }
```
