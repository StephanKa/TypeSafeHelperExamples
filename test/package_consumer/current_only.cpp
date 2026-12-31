#include <myproject/units/current.hpp>

static_assert(myproject::units::current::Milliampere{ -2 } + myproject::units::current::Milliampere{ 1 } == myproject::units::current::Milliampere{ -1 });
