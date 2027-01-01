#include <cstdint>
#include <iostream>
#include <myproject/units.hpp>

int main()
{
    using myproject::units::AdcCount;
    using myproject::units::Millivolt;
    using myproject::units::ToAdc;
    using myproject::units::ToMillivolts;
    using myproject::units::ToVolts;

    constexpr AdcCount ADC_MAXIMUM{ 4095 };
    constexpr Millivolt REFERENCE{ 3300 };
    constexpr AdcCount SAMPLE{ 2048 };
    constexpr myproject::units::adc::Config CONFIG{ .maximum = ADC_MAXIMUM, .reference = REFERENCE };

    const auto voltage = SAMPLE.conv(ToMillivolts{}, CONFIG);
    if (!voltage) {
        std::cerr << "ADC to voltage conversion failed\n";
        return 1;
    }
    const auto count = voltage->conv(ToAdc{}, CONFIG);
    if (!count) {
        std::cerr << "Voltage to ADC conversion failed\n";
        return 1;
    }
    const auto volts = voltage->conv(ToVolts{});
    if (!volts) {
        std::cerr << "Millivolt to volt conversion failed\n";
        return 1;
    }
    std::cout << SAMPLE.value() << " ADC counts = " << voltage->value() << " mV (" << volts->value() << " V); converted back: " << count->value() << " counts\n";
}
