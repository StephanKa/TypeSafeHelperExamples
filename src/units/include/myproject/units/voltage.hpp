#pragma once

#include <expected>
#include <myproject/units/core.hpp>

namespace myproject::units {

namespace voltage {
    using Millivolt = Quantity<struct MillivoltTag>;
    using Volt = Quantity<struct VoltTag, double>;
}// namespace voltage

using MillivoltTag = voltage::MillivoltTag;
using VoltTag = voltage::VoltTag;
using Millivolt = voltage::Millivolt;
using Volt = voltage::Volt;

struct ToMillivolts
{
};

struct ToVolts
{
};

namespace conversion::detail {

    inline constexpr auto TO_VOLTS = [](Millivolt value) noexcept -> std::expected<Volt, ConversionError> { return Volt{ static_cast<double>(value.value()) / 1000.0 }; };

    template<> struct BuiltinConversion<Millivolt, ToVolts> : DirectConversion<TO_VOLTS>
    {
    };

}// namespace conversion::detail

}// namespace myproject::units
