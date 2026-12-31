#include <array>
#include <cstdint>
#include <myproject/deadline.hpp>
#include <myproject/hardware.hpp>
#include <myproject/state_machine.hpp>
#include <myproject/strong.hpp>
#include <myproject/typed_flags.hpp>

namespace {
struct SysTickClock
{
};
using SysTick = myproject::deadline::Tick<SysTickClock>;
using SysDuration = myproject::deadline::Duration<SysTickClock>;

enum class UartError : std::uint32_t {
    parity = 1,
    overrun = 2,
};
using UartErrors = myproject::typed_flags::Flags<UartError>;

struct ChannelTag
{
};
using Channel = myproject::strong::Strong<int, ChannelTag>;

enum class State {
    idle,
    busy,
};
enum class Event {
    start,
    done,
};
using Row = myproject::state_machine::Transition<State, Event>;
constexpr std::array<Row, 4> STATE_TABLE{
    Row{ State::idle, Event::start, State::busy },
    Row{ State::idle, Event::done, State::idle },
    Row{ State::busy, Event::start, State::busy },
    Row{ State::busy, Event::done, State::idle },
};
static_assert(SysTick{ 16 }.reached(SysTick{ 0xfffffff0u }));
static_assert((SysTick{ 16 } + SysDuration{ 32 }).value() == 48);
static_assert((UartErrors{ UartError::parity } | UartError::overrun).has(UartError::overrun));
static_assert(Channel{ 3 }.get() == 3);
static_assert(myproject::state_machine::complete<State, Event, 2, 2>(STATE_TABLE));
static_assert(myproject::state_machine::reachable<State, Event, 2>(State::idle, STATE_TABLE));
static_assert(myproject::hardware::OutputPin<myproject::hardware::MockOutputPin>);
}// namespace

int main()
{
    myproject::hardware::MockOutputPin led;
    led.set(true);
    return led.level() ? 0 : 1;
}
