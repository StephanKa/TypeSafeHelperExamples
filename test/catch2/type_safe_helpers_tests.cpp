#include <catch2/catch_all.hpp>

#include <array>
#include <cstdint>
#include <myproject/deadline.hpp>
#include <myproject/hardware.hpp>
#include <myproject/state_machine.hpp>
#include <myproject/strong.hpp>
#include <myproject/typed_flags.hpp>
#include <optional>
#include <type_traits>

namespace {
struct SysTickClock
{
};
struct RtcClock
{
};
using SysTick = myproject::deadline::Tick<SysTickClock>;
using SysDuration = myproject::deadline::Duration<SysTickClock>;
using RtcTick = myproject::deadline::Tick<RtcClock>;

static_assert((SysTick{ 0xfffffff0u } + SysDuration{ 32 }).value() == 16);
static_assert(SysTick{ 16 }.reached(SysTick{ 0xfffffff0u }));
static_assert(!SysTick{ 0xfffffff0u }.reached(SysTick{ 16 }));
static_assert((SysTick{ 16 } - SysTick{ 0xfffffff0u }).value() == 32);
static_assert(!std::is_invocable_v<decltype(&SysTick::reached), SysTick, RtcTick>);

enum class UartError : std::uint32_t {
    parity = 1,
    overrun = 2,
};
using UartErrors = myproject::typed_flags::Flags<UartError>;
static_assert((UartErrors{ UartError::parity } | UartError::overrun).has(UartError::overrun));
static_assert((UartErrors{ UartError::parity } & UartError::overrun).none());
static_assert(~UartErrors{} != UartErrors{});

struct ChannelTag
{
};
struct GainTag
{
};
using Channel = myproject::strong::Strong<int, ChannelTag>;
using Gain = myproject::strong::Strong<float, GainTag>;
static_assert(Channel{ 2 }.get() == 2);
static_assert(Gain{ 1.5F }.get() == 1.5F);
static_assert(!std::is_convertible_v<double, Gain>);
static_assert(!std::is_convertible_v<int, Gain>);

enum class State {
    idle,
    busy,
};
enum class Event {
    start,
    done,
};

using Row = myproject::state_machine::Transition<State, Event>;
constexpr std::array<Row, 4> COMPLETE_TABLE{
    Row{ State::idle, Event::start, State::busy },
    Row{ State::idle, Event::done, State::idle },
    Row{ State::busy, Event::start, State::busy },
    Row{ State::busy, Event::done, State::idle },
};
constexpr std::array<Row, 3> INCOMPLETE_TABLE{
    Row{ State::idle, Event::start, State::busy },
    Row{ State::idle, Event::done, State::idle },
    Row{ State::busy, Event::done, State::idle },
};
static_assert(myproject::state_machine::complete<State, Event, 2, 2>(COMPLETE_TABLE));
static_assert(!myproject::state_machine::complete<State, Event, 2, 2>(INCOMPLETE_TABLE));
static_assert(myproject::state_machine::reachable<State, Event, 2>(State::idle, COMPLETE_TABLE));
static_assert(myproject::state_machine::transition(COMPLETE_TABLE, State::idle, Event::start) == State::busy);
static_assert(myproject::state_machine::transition(COMPLETE_TABLE, State::busy, Event::done) == State::idle);

template<typename Output>
concept LedOutput = myproject::hardware::OutputPin<Output>;

static_assert(LedOutput<myproject::hardware::MockOutputPin>);
static_assert(myproject::hardware::InputPin<myproject::hardware::MockInputPin>);
static_assert(myproject::hardware::SpiBus<myproject::hardware::MockSpiBus>);
static_assert(myproject::hardware::I2cBus<myproject::hardware::MockI2cBus>);
static_assert(myproject::hardware::DmaBuffer<myproject::hardware::MockDmaBuffer<16>, std::uint8_t>);
}// namespace

TEST_CASE("Deadline ticks compare only within the clock domain", "[deadline]")
{
    constexpr SysTick now{ 16 };
    constexpr SysTick deadline{ 0xfffffff0u };
    REQUIRE(now.reached(deadline));
    REQUIRE(now.elapsedSince(deadline).value() == 32);
}

TEST_CASE("Typed flags combine and inspect one enum domain", "[typed_flags]")
{
    UartErrors errors = UartErrors{ UartError::parity } | UartError::overrun;
    REQUIRE(errors.has(UartError::parity));
    REQUIRE(errors.has(UartError::overrun));
    REQUIRE(errors.hasAll(UartErrors{ UartError::parity } | UartError::overrun));
}

TEST_CASE("Strong values retain exact underlying types", "[strong]")
{
    const Channel channel{ 3 };
    const Gain gain{ 2.25F };
    REQUIRE(channel.get() == 3);
    REQUIRE(gain.get() == 2.25F);
}

TEST_CASE("State machine tables select and reject transitions", "[state_machine]")
{
    REQUIRE(myproject::state_machine::transition(COMPLETE_TABLE, State::idle, Event::start) == State::busy);
    REQUIRE(myproject::state_machine::transition(COMPLETE_TABLE, State::busy, Event::start) == State::busy);
    REQUIRE(!myproject::state_machine::transition(COMPLETE_TABLE, State::idle, static_cast<Event>(99)));
}

TEST_CASE("Hardware concepts work with mock implementations", "[hardware]")
{
    myproject::hardware::MockOutputPin led;
    led.set(true);
    REQUIRE(led.level());

    myproject::hardware::MockInputPin input{ false };
    REQUIRE_FALSE(input.read());

    myproject::hardware::MockSpiBus spi;
    std::array<std::uint8_t, 2> tx{ 0x12, 0x34 };
    std::array<std::uint8_t, 2> rx{};
    spi.transfer(tx, rx);
    REQUIRE(spi.transferred() == 2);
    REQUIRE(rx == tx);

    myproject::hardware::MockI2cBus i2c;
    i2c.write(0x50, tx);
    REQUIRE(i2c.address() == 0x50);
    REQUIRE(i2c.written() == 2);

    myproject::hardware::MockDmaBuffer<16> dma;
    REQUIRE(dma.size() == 16);
    REQUIRE(dma.data() != nullptr);
}
