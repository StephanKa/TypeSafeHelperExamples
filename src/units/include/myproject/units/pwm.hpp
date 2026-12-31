#pragma once

#include <expected>
#include <myproject/units/core.hpp>

namespace myproject::units {

namespace pwm {
    using Count = Quantity<struct PwmCountTag>;
    using DutyCycle = Quantity<struct DutyCycleTag>;
}// namespace pwm

using PwmCountTag = pwm::PwmCountTag;
using DutyCycleTag = pwm::DutyCycleTag;
using PwmCount = pwm::Count;
using DutyCycle = pwm::DutyCycle;

struct ToPwmCounts
{
};

struct ToDutyCycle
{
};

namespace pwm {

    struct Config
    {
        PwmCount maximum;
    };

    [[nodiscard]] constexpr auto makeConverter(PwmCount maximum)
    {
        const auto forward = [maximum](PwmCount count) noexcept -> std::expected<DutyCycle, ConversionError> {
            if (maximum.value() == 0) { return std::unexpected{ ConversionError::invalidPwmMaximum }; }
            if (count > maximum) { return std::unexpected{ ConversionError::outOfRange }; }
            return detail::scale<DutyCycle>(count.value(), 10'000, maximum.value());
        };
        const auto reverse = [maximum](DutyCycle duty) noexcept -> std::expected<PwmCount, ConversionError> {
            if (maximum.value() == 0) { return std::unexpected{ ConversionError::invalidPwmMaximum }; }
            if (duty.value() > 10'000) { return std::unexpected{ ConversionError::outOfRange }; }
            return detail::scale<PwmCount>(duty.value(), maximum.value(), 10'000);
        };
        return conversion::Converter<PwmCount, DutyCycle, decltype(forward), decltype(reverse)>{ forward, reverse };
    }

}// namespace pwm

namespace conversion::detail {

    inline constexpr auto PWM_CONVERTER_FACTORY = [](const pwm::Config &config) { return pwm::makeConverter(config.maximum); };

    template<> struct BuiltinConversion<PwmCount, ToDutyCycle> : ForwardConversion<PWM_CONVERTER_FACTORY>
    {
    };

    template<> struct BuiltinConversion<DutyCycle, ToPwmCounts> : ReverseConversion<PWM_CONVERTER_FACTORY>
    {
    };

}// namespace conversion::detail

}// namespace myproject::units
