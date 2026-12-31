#include <myproject/units/time.hpp>

static_assert(myproject::units::time::Millisecond{ 1 } + myproject::units::time::Millisecond{ 1 } == myproject::units::time::Millisecond{ 2 });
