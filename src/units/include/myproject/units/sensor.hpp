#pragma once

#include <cstdint>
#include <expected>
#include <limits>
#include <myproject/units/current.hpp>
#include <myproject/units/voltage.hpp>

namespace myproject::units {

namespace sensor {

    struct Config
    {
        Millivolt offset;
        std::uint32_t numerator;
        std::uint32_t denominator;
    };

    [[nodiscard]] constexpr auto makeConverter(Millivolt offset, std::uint32_t numerator, std::uint32_t denominator)
    {
        const auto forward = [offset, numerator, denominator](Millivolt voltage) noexcept -> std::expected<Milliampere, ConversionError> {
            if (numerator == 0 || denominator == 0) { return std::unexpected{ ConversionError::invalidSensorGain }; }
            const auto difference = std::int64_t{ voltage.value() } - offset.value();
            const bool negative = difference < 0;
            const auto magnitude = static_cast<std::uint64_t>(negative ? -difference : difference);
            const auto scaled = magnitude * numerator / denominator;
            const auto limit = std::uint64_t{ std::numeric_limits<std::int32_t>::max() } + (negative ? 1U : 0U);
            if (scaled > limit) { return std::unexpected{ ConversionError::outOfRange }; }
            const auto result = negative ? -static_cast<std::int64_t>(scaled) : static_cast<std::int64_t>(scaled);
            return Milliampere{ static_cast<std::int32_t>(result) };
        };
        const auto reverse = [offset, numerator, denominator](Milliampere current) noexcept -> std::expected<Millivolt, ConversionError> {
            if (numerator == 0 || denominator == 0) { return std::unexpected{ ConversionError::invalidSensorGain }; }
            const auto value = std::int64_t{ current.value() };
            const bool negative = value < 0;
            const auto magnitude = static_cast<std::uint64_t>(negative ? -value : value);
            const auto scaled = magnitude * denominator / numerator;
            if (negative && scaled > offset.value()) { return std::unexpected{ ConversionError::outOfRange }; }
            if (!negative && scaled > std::numeric_limits<std::uint32_t>::max() - offset.value()) { return std::unexpected{ ConversionError::outOfRange }; }
            const auto result = negative ? std::uint64_t{ offset.value() } - scaled : std::uint64_t{ offset.value() } + scaled;
            return Millivolt{ static_cast<std::uint32_t>(result) };
        };
        return conversion::Converter<Millivolt, Milliampere, decltype(forward), decltype(reverse)>{ forward, reverse };
    }

}// namespace sensor

namespace conversion::detail {

    inline constexpr auto SENSOR_CONVERTER_FACTORY = [](const sensor::Config &config) { return sensor::makeConverter(config.offset, config.numerator, config.denominator); };

    template<> struct BuiltinConversion<Millivolt, ToMilliamps> : ForwardConversion<SENSOR_CONVERTER_FACTORY>
    {
    };

    template<> struct BuiltinConversion<Milliampere, ToMillivolts> : ReverseConversion<SENSOR_CONVERTER_FACTORY>
    {
    };

}// namespace conversion::detail

}// namespace myproject::units
