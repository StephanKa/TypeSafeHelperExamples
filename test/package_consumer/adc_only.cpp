#include <myproject/units/adc.hpp>

constexpr myproject::units::adc::Config CONFIG{ myproject::units::adc::Count{ 4095 }, myproject::units::voltage::Millivolt{ 3300 } };
static_assert(myproject::units::adc::Count{ 4095 }.conv(myproject::units::ToMillivolts{}, CONFIG) == myproject::units::voltage::Millivolt{ 3300 });
static_assert(myproject::units::voltage::Millivolt{ 1650 }.conv(myproject::units::ToAdc{}, CONFIG) == myproject::units::adc::Count{ 2047 });
