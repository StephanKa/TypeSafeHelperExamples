#pragma once

#include <cstdint>
#include <expected>
#include <myproject/units/time.hpp>

namespace myproject::units {

namespace timer {

    struct Config
    {
        std::uint32_t ticksPerSecond;
    };

    [[nodiscard]] constexpr auto makeConverter(std::uint32_t ticksPerSecond)
    {
        const auto forward = [ticksPerSecond](TimerTick ticks) noexcept -> std::expected<Microsecond, ConversionError> {
            if (ticksPerSecond == 0) { return std::unexpected{ ConversionError::invalidTimerFrequency }; }
            return detail::scale<Microsecond>(ticks.value(), 1'000'000, ticksPerSecond);
        };
        const auto reverse = [ticksPerSecond](Microsecond duration) noexcept -> std::expected<TimerTick, ConversionError> {
            if (ticksPerSecond == 0) { return std::unexpected{ ConversionError::invalidTimerFrequency }; }
            return detail::scale<TimerTick>(duration.value(), ticksPerSecond, 1'000'000);
        };
        return conversion::Converter<TimerTick, Microsecond, decltype(forward), decltype(reverse)>{ forward, reverse };
    }

}// namespace timer

namespace conversion::detail {

    inline constexpr auto TIMER_CONVERTER_FACTORY = [](const timer::Config &config) { return timer::makeConverter(config.ticksPerSecond); };

    template<> struct BuiltinConversion<TimerTick, ToMicroseconds> : ForwardConversion<TIMER_CONVERTER_FACTORY>
    {
    };

    template<> struct BuiltinConversion<Microsecond, ToTicks> : ReverseConversion<TIMER_CONVERTER_FACTORY>
    {
    };

}// namespace conversion::detail

}// namespace myproject::units
