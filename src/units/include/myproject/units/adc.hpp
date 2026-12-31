#pragma once

#include <cstdint>
#include <expected>
#include <myproject/units/voltage.hpp>

namespace myproject::units {

namespace adc {
    using Count = Quantity<struct AdcCountTag>;
}// namespace adc

using AdcCountTag = adc::AdcCountTag;
using AdcCount = adc::Count;

struct ToAdc
{
};

namespace adc {

    struct Config
    {
        AdcCount maximum;
        Millivolt reference;
    };

    [[nodiscard]] constexpr auto makeConverter(AdcCount maximum, Millivolt reference)
    {
        const auto forward = [maximum, reference](AdcCount count) noexcept -> std::expected<Millivolt, ConversionError> {
            if (maximum.value() == 0) { return std::unexpected{ ConversionError::invalidAdcMaximum }; }
            if (count > maximum) { return std::unexpected{ ConversionError::outOfRange }; }
            const auto scaled = std::uint64_t{ count.value() } * reference.value() / maximum.value();
            return Millivolt{ static_cast<std::uint32_t>(scaled) };
        };
        const auto reverse = [maximum, reference](Millivolt voltage) noexcept -> std::expected<AdcCount, ConversionError> {
            if (maximum.value() == 0) { return std::unexpected{ ConversionError::invalidAdcMaximum }; }
            if (reference.value() == 0) { return std::unexpected{ ConversionError::invalidReferenceVoltage }; }
            if (voltage > reference) { return std::unexpected{ ConversionError::outOfRange }; }
            const auto scaled = std::uint64_t{ voltage.value() } * maximum.value() / reference.value();
            return AdcCount{ static_cast<std::uint32_t>(scaled) };
        };
        return conversion::Converter<AdcCount, Millivolt, decltype(forward), decltype(reverse)>{ forward, reverse };
    }

}// namespace adc

namespace conversion::detail {

    inline constexpr auto ADC_CONVERTER_FACTORY = [](const adc::Config &config) { return adc::makeConverter(config.maximum, config.reference); };

    template<> struct BuiltinConversion<Millivolt, ToAdc> : ReverseConversion<ADC_CONVERTER_FACTORY>
    {
    };

    template<> struct BuiltinConversion<AdcCount, ToMillivolts> : ForwardConversion<ADC_CONVERTER_FACTORY>
    {
    };

}// namespace conversion::detail

}// namespace myproject::units
