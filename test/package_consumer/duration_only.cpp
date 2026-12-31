#include <myproject/units/duration.hpp>

static_assert(myproject::units::time::Millisecond{ 2 }.conv(myproject::units::ToMicroseconds{}) == myproject::units::time::Microsecond{ 2000 });
static_assert(myproject::units::time::Microsecond{ 2000 }.conv(myproject::units::ToMilliseconds{}) == myproject::units::time::Millisecond{ 2 });
