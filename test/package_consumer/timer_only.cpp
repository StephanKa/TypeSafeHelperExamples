#include <myproject/units/timer.hpp>

constexpr myproject::units::timer::Config CONFIG{ 2'000'000 };
static_assert(myproject::units::time::TimerTick{ 42 }.conv(myproject::units::ToMicroseconds{}, CONFIG) == myproject::units::time::Microsecond{ 21 });
static_assert(myproject::units::time::Microsecond{ 21 }.conv(myproject::units::ToTicks{}, CONFIG) == myproject::units::time::TimerTick{ 42 });
