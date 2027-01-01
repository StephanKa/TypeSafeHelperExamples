#include <catch2/catch_all.hpp>

#include <array>
#include <cstdint>
#include <myproject/deadline.hpp>
#include <myproject/hardware.hpp>
#include <myproject/state_machine.hpp>
#include <myproject/strong.hpp>
#include <myproject/typed_flags.hpp>
#include <optional>
#include <span>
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

static_assert((SysTick{ 0xfffffff0U } + SysDuration{ 32 }).value() == 16);
static_assert(SysTick{ 16 }.reached(SysTick{ 0xfffffff0U }));
static_assert(!SysTick{ 0xfffffff0U }.reached(SysTick{ 16 }));
static_assert((SysTick{ 16 } - SysTick{ 0xfffffff0U }).value() == 32);
static_assert(!std::is_invocable_v<decltype(&SysTick::reached), SysTick, RtcTick>);

enum class UartError : std::uint32_t {// NOLINT(performance-enum-size): Exercises a 32-bit flag enum.
    Parity = 1,
    Overrun = 2,
};
using UartErrors = myproject::typed_flags::Flags<UartError>;
static_assert((UartErrors{ UartError::Parity } | UartError::Overrun).has(UartError::Overrun));
static_assert((UartErrors{ UartError::Parity } & UartError::Overrun).none());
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

enum class State : std::uint8_t {
    Idle = 0,
    Busy = 1,
    Invalid = 99,
};
enum class Event : std::uint8_t {
    Start = 0,
    Done = 1,
    Invalid = 99,
};

using Row = myproject::state_machine::Transition<State, Event>;
constexpr std::array<Row, 4> COMPLETE_TABLE{
    Row{ .m_from = State::Idle, .m_event = Event::Start, .m_to = State::Busy },
    Row{ .m_from = State::Idle, .m_event = Event::Done, .m_to = State::Idle },
    Row{ .m_from = State::Busy, .m_event = Event::Start, .m_to = State::Busy },
    Row{ .m_from = State::Busy, .m_event = Event::Done, .m_to = State::Idle },
};
constexpr std::array<Row, 3> INCOMPLETE_TABLE{
    Row{ .m_from = State::Idle, .m_event = Event::Start, .m_to = State::Busy },
    Row{ .m_from = State::Idle, .m_event = Event::Done, .m_to = State::Idle },
    Row{ .m_from = State::Busy, .m_event = Event::Done, .m_to = State::Idle },
};
constexpr std::array<Row, 1> INVALID_TRANSITIONS{
    Row{ .m_from = State::Idle, .m_event = Event::Start, .m_to = State::Invalid },
};
static_assert(myproject::state_machine::complete<State, Event, 2, 2>(COMPLETE_TABLE));
static_assert(!myproject::state_machine::complete<State, Event, 2, 2>(INCOMPLETE_TABLE));
static_assert(myproject::state_machine::reachable<State, Event, 2>(State::Idle, COMPLETE_TABLE));
static_assert(!myproject::state_machine::reachable<State, Event, 2>(State::Invalid, COMPLETE_TABLE));
static_assert(!myproject::state_machine::reachable<State, Event, 2>(State::Idle, INVALID_TRANSITIONS));
static_assert(myproject::state_machine::transition(COMPLETE_TABLE, State::Idle, Event::Start) == State::Busy);
static_assert(myproject::state_machine::transition(COMPLETE_TABLE, State::Busy, Event::Done) == State::Idle);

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
    constexpr SysTick NOW{ 16 };
    constexpr SysTick DEADLINE{ 0xfffffff0U };
    REQUIRE(NOW.reached(DEADLINE));
    REQUIRE(NOW.elapsedSince(DEADLINE).value() == 32);
}

TEST_CASE("Typed flags combine and inspect one enum domain", "[typed_flags]")
{
    const UartErrors errors = UartErrors{ UartError::Parity } | UartError::Overrun;
    REQUIRE(errors.has(UartError::Parity));
    REQUIRE(errors.has(UartError::Overrun));
    REQUIRE(errors.hasAll(UartErrors{ UartError::Parity } | UartError::Overrun));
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
    REQUIRE(myproject::state_machine::transition(COMPLETE_TABLE, State::Idle, Event::Start) == State::Busy);
    REQUIRE(myproject::state_machine::transition(COMPLETE_TABLE, State::Busy, Event::Start) == State::Busy);
    REQUIRE(!myproject::state_machine::transition(COMPLETE_TABLE, State::Idle, Event::Invalid));
}

TEST_CASE("Hardware concepts work with mock implementations", "[hardware]")
{
    myproject::hardware::MockOutputPin led;
    led.set(true);
    REQUIRE(led.level());

    const myproject::hardware::MockInputPin input{ false };
    REQUIRE_FALSE(input.read());

    myproject::hardware::MockSpiBus spi;
    std::array<std::uint8_t, 2> transmit{ 0x12, 0x34 };
    std::array<std::uint8_t, 2> receive{};
    spi.transfer(transmit, receive);
    REQUIRE(spi.transferred() == 2);
    REQUIRE(receive == transmit);

    myproject::hardware::MockI2cBus i2c;
    i2c.write(0x50, transmit);
    REQUIRE(i2c.address() == 0x50);
    REQUIRE(i2c.written() == 2);

    myproject::hardware::MockDmaBuffer<16> dma;
    REQUIRE(dma.size() == 16);
    REQUIRE(dma.data() != nullptr);
}

TEST_CASE("Mock SPI transfers preserve bounds and forward overlap behavior", "[hardware]")
{
    myproject::hardware::MockSpiBus spi;
    std::array<std::uint8_t, 4> bytes{ 1, 2, 3, 4 };
    spi.transfer(std::span{ bytes }.first<3>(), std::span{ bytes }.subspan<1>());
    REQUIRE(spi.transferred() == 3);
    REQUIRE(bytes == std::array<std::uint8_t, 4>{ 1, 1, 1, 1 });

    std::array<std::uint8_t, 2> receive{};
    spi.transfer(bytes, receive);
    REQUIRE(spi.transferred() == 2);
    REQUIRE(receive == std::array<std::uint8_t, 2>{ 1, 1 });
}
