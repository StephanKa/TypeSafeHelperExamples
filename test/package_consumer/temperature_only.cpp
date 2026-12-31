#include <myproject/units/temperature.hpp>

static_assert(myproject::units::temperature::Celsius{ 0 }.conv(myproject::units::ToFahrenheit{}) == myproject::units::temperature::Fahrenheit{ 32 });
static_assert(myproject::units::temperature::Fahrenheit{ 32 }.conv(myproject::units::ToCelsius{}) == myproject::units::temperature::Celsius{ 0 });
