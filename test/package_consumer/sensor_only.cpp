#include <myproject/units/sensor.hpp>

constexpr myproject::units::sensor::Config CONFIG{ myproject::units::voltage::Millivolt{ 1650 }, 2, 1 };
static_assert(myproject::units::voltage::Millivolt{ 1600 }.conv(myproject::units::ToMilliamps{}, CONFIG) == myproject::units::current::Milliampere{ -100 });
static_assert(myproject::units::current::Milliampere{ -100 }.conv(myproject::units::ToMillivolts{}, CONFIG) == myproject::units::voltage::Millivolt{ 1600 });
