// Exercise the reverse of the umbrella header's include order.
#include <myproject/units/voltage.hpp>

#include <myproject/units/timer.hpp>

#include <myproject/units/time.hpp>

#include <myproject/units/temperature.hpp>

#include <myproject/units/sensor.hpp>

#include <myproject/units/pwm.hpp>

#include <myproject/units/duration.hpp>

#include <myproject/units/current.hpp>

#include <myproject/units/adc.hpp>

constexpr myproject::units::voltage::Millivolt READING{ 1650 };
constexpr myproject::units::adc::Config ADC_CONFIG{ myproject::units::adc::Count{ 4095 }, myproject::units::voltage::Millivolt{ 3300 } };
constexpr myproject::units::sensor::Config SENSOR_CONFIG{ myproject::units::voltage::Millivolt{ 1650 }, 2, 1 };
static_assert(READING.conv(myproject::units::ToAdc{}, ADC_CONFIG) == myproject::units::adc::Count{ 2047 });
static_assert(READING.conv(myproject::units::ToVolts{}) == myproject::units::voltage::Volt{ 1.65 });
static_assert(READING.conv(myproject::units::ToMilliamps{}, SENSOR_CONFIG) == myproject::units::current::Milliampere{ 0 });
