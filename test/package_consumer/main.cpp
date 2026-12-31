#include <myproject/factorial.hpp>
#include <myproject/units.hpp>
#include <myproject/version.hpp>

static_assert(myproject::factorial(5) == 120);
constexpr auto ADC_CONVERTER = myproject::units::adc::makeConverter(myproject::units::AdcCount{ 4095 }, myproject::units::Millivolt{ 3300 });
static_assert(ADC_CONVERTER.to(myproject::units::AdcCount{ 4095 }) == myproject::units::Millivolt{ 3300 });

int main() { return myproject::version_string().empty() ? 1 : 0; }
