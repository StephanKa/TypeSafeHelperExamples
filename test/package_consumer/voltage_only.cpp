#include <myproject/units/voltage.hpp>

static_assert(myproject::units::voltage::Millivolt{ 1650 }.conv(myproject::units::ToVolts{}) == myproject::units::voltage::Volt{ 1.65 });
