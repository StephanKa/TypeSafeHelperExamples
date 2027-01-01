#pragma once

#include <expected>
#include <limits>
#include <myproject/units/core.hpp>

namespace myproject::units {

namespace temperature {
    using Celsius = Quantity<struct CelsiusTag, double>;
    using Fahrenheit = Quantity<struct FahrenheitTag, double>;
}// namespace temperature

using CelsiusTag = temperature::CelsiusTag;
using FahrenheitTag = temperature::FahrenheitTag;
using Celsius = temperature::Celsius;
using Fahrenheit = temperature::Fahrenheit;

struct ToCelsius
{
};

struct ToFahrenheit
{
};

namespace detail {

    [[nodiscard]] constexpr bool isFinite(double value) noexcept
    {
        constexpr auto MAX = std::numeric_limits<double>::max();
        return value >= -MAX && value <= MAX;
    }

}// namespace detail

namespace temperature {

    [[nodiscard]] constexpr auto makeConverter()
    {
        const auto forward = [](Celsius value) noexcept -> std::expected<Fahrenheit, ConversionError> {
            if (!detail::isFinite(value.value())) { return std::unexpected{ ConversionError::nonFinite }; }
            const auto halfScaled = value.value() * 0.9;
            constexpr auto HALF_MAX = std::numeric_limits<double>::max() / 2.0;
            if (halfScaled > HALF_MAX || halfScaled < -HALF_MAX) { return std::unexpected{ ConversionError::outOfRange }; }
            const auto result = (halfScaled * 2.0) + 32.0;
            if (!detail::isFinite(result)) { return std::unexpected{ ConversionError::outOfRange }; }
            return Fahrenheit{ result };
        };
        const auto reverse = [](Fahrenheit value) noexcept -> std::expected<Celsius, ConversionError> {
            if (!detail::isFinite(value.value())) { return std::unexpected{ ConversionError::nonFinite }; }
            return Celsius{ ((value.value() / 9.0) * 5.0) - ((32.0 / 9.0) * 5.0) };
        };
        return conversion::Converter<Celsius, Fahrenheit, decltype(forward), decltype(reverse)>{ forward, reverse };
    }

}// namespace temperature

namespace conversion::detail {

    template<> struct BuiltinConversion<Celsius, ToFahrenheit> : ForwardConversion<&temperature::makeConverter>
    {
    };

    template<> struct BuiltinConversion<Fahrenheit, ToCelsius> : ReverseConversion<&temperature::makeConverter>
    {
    };

}// namespace conversion::detail

}// namespace myproject::units
