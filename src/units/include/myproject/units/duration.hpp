#pragma once

#include <expected>
#include <myproject/units/time.hpp>

namespace myproject::units {

namespace duration {

    [[nodiscard]] constexpr auto makeConverter()
    {
        const auto forward = [](Millisecond value) noexcept -> std::expected<Microsecond, ConversionError> { return detail::scale<Microsecond>(value.value(), 1'000, 1); };
        const auto reverse = [](Microsecond value) noexcept -> std::expected<Millisecond, ConversionError> { return detail::scale<Millisecond>(value.value(), 1, 1'000); };
        return conversion::Converter<Millisecond, Microsecond, decltype(forward), decltype(reverse)>{ forward, reverse };
    }

}// namespace duration

namespace conversion::detail {

    template<> struct BuiltinConversion<Millisecond, ToMicroseconds> : ForwardConversion<&duration::makeConverter>
    {
    };

    template<> struct BuiltinConversion<Microsecond, ToMilliseconds> : ReverseConversion<&duration::makeConverter>
    {
    };

}// namespace conversion::detail

}// namespace myproject::units
