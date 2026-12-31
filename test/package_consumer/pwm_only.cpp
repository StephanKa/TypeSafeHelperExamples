#include <myproject/units/pwm.hpp>

constexpr myproject::units::pwm::Config CONFIG{ myproject::units::pwm::Count{ 100 } };
static_assert(myproject::units::pwm::Count{ 25 }.conv(myproject::units::ToDutyCycle{}, CONFIG) == myproject::units::pwm::DutyCycle{ 2500 });
static_assert(myproject::units::pwm::DutyCycle{ 2500 }.conv(myproject::units::ToPwmCounts{}, CONFIG) == myproject::units::pwm::Count{ 25 });
