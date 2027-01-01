#pragma once

#include <compare>
#include <concepts>
#include <cstdint>
#include <expected>
#include <limits>
#include <type_traits>
#include <utility>

namespace myproject::units {

template<typename Rep>
concept QuantityRep = (std::integral<Rep> && !std::same_as<std::remove_cv_t<Rep>, bool>) || std::floating_point<Rep>;

namespace conversion {

    template<typename Tag>
    concept ConversionTag = std::is_class_v<Tag> && std::is_empty_v<Tag> && std::same_as<Tag, std::remove_cvref_t<Tag>>;

    namespace detail {
        template<typename Source, ConversionTag Destination> struct BuiltinConversion
        {
        };
    }// namespace detail

    template<typename Source, ConversionTag Destination> struct QuantityConversion : detail::BuiltinConversion<Source, Destination>
    {
    };

}// namespace conversion

template<typename Tag, QuantityRep Rep = std::uint32_t> class Quantity
{
  public:
    explicit constexpr Quantity(Rep value) noexcept : m_value(value) {}

    [[nodiscard]] constexpr Rep value() const noexcept { return m_value; }

    template<conversion::ConversionTag Destination, typename... Args>
        requires requires(const Quantity &value, Args &&...args) { conversion::QuantityConversion<Quantity, Destination>::convert(value, std::forward<Args>(args)...); }
    [[nodiscard]] constexpr auto conv([[maybe_unused]] Destination destination, Args &&...args) const
    { return conversion::QuantityConversion<Quantity, Destination>::convert(*this, std::forward<Args>(args)...); }

    template<typename C>
        requires requires(const C &converter, const Quantity &value) { converter.to(value); }
    [[nodiscard]] constexpr auto convertForward(const C &converter) const
    { return converter.to(*this); }

    template<typename C>
        requires requires(const C &converter, const Quantity &value) { converter.from(value); }
    [[nodiscard]] constexpr auto convertReverse(const C &converter) const
    { return converter.from(*this); }

    friend constexpr Quantity operator+(Quantity left, Quantity right) noexcept
    {
        left.m_value += right.m_value;
        return left;
    }

    friend constexpr Quantity operator-(Quantity left, Quantity right) noexcept
    {
        left.m_value -= right.m_value;
        return left;
    }

    template<QuantityRep Scalar> friend constexpr auto operator*(Quantity quantity, Scalar scalar) noexcept
    {
        using Result = decltype(quantity.m_value * scalar);
        return Quantity<Tag, Result>{ static_cast<Result>(quantity.m_value) * static_cast<Result>(scalar) };
    }

    template<QuantityRep Scalar> friend constexpr auto operator*(Scalar scalar, Quantity quantity) noexcept { return quantity * scalar; }

    template<QuantityRep Scalar> friend constexpr auto operator/(Quantity quantity, Scalar scalar) noexcept
    {
        using Result = decltype(quantity.m_value / scalar);
        return Quantity<Tag, Result>{ static_cast<Result>(quantity.m_value) / static_cast<Result>(scalar) };
    }

    friend constexpr Quantity operator&(Quantity left, Quantity right) noexcept
        requires std::integral<Rep>
    {
        left.m_value &= right.m_value;
        return left;
    }

    friend constexpr Quantity operator|(Quantity left, Quantity right) noexcept
        requires std::integral<Rep>
    {
        left.m_value |= right.m_value;
        return left;
    }

    friend constexpr Quantity operator^(Quantity left, Quantity right) noexcept
        requires std::integral<Rep>
    {
        left.m_value ^= right.m_value;
        return left;
    }

    friend constexpr Quantity operator~(Quantity quantity) noexcept
        requires std::integral<Rep>
    { return Quantity{ static_cast<Rep>(~quantity.m_value) }; }

    template<std::integral Shift> friend constexpr Quantity operator<<(Quantity quantity, Shift shift) noexcept
        requires std::integral<Rep>
    {
        quantity.m_value = static_cast<Rep>(quantity.m_value << static_cast<unsigned int>(shift));
        return quantity;
    }

    template<std::integral Shift> friend constexpr Quantity operator>>(Quantity quantity, Shift shift) noexcept
        requires std::integral<Rep>
    {
        quantity.m_value = static_cast<Rep>(quantity.m_value >> static_cast<unsigned int>(shift));
        return quantity;
    }

    constexpr auto operator<=>(const Quantity &) const = default;

  private:
    Rep m_value;
};

// Preserve the public error names and representation.
// NOLINTBEGIN(readability-identifier-naming,performance-enum-size)
enum class ConversionError {
    invalidAdcMaximum,
    invalidReferenceVoltage,
    outOfRange,
    invalidTimerFrequency,
    invalidPwmMaximum,
    invalidSensorGain,
    nonFinite,
    invalidScale,
};
// NOLINTEND(readability-identifier-naming,performance-enum-size)

namespace detail {

    template<typename Result> [[nodiscard]] constexpr std::expected<Result, ConversionError> scale(std::uint32_t value, std::uint32_t numerator, std::uint32_t denominator) noexcept
    {
        if (denominator == 0) { return std::unexpected{ ConversionError::invalidScale }; }
        const auto scaled = std::uint64_t{ value } * numerator / denominator;
        if (scaled > std::numeric_limits<std::uint32_t>::max()) { return std::unexpected{ ConversionError::outOfRange }; }
        return Result{ static_cast<std::uint32_t>(scaled) };
    }

}// namespace detail

namespace conversion {

    template<typename From, typename To, typename Forward, typename Reverse, typename Error = ConversionError>
        requires requires(const Forward &forward, const Reverse &reverse, From from, To destination) {
            { forward(from) } -> std::same_as<std::expected<To, Error>>;
            { reverse(destination) } -> std::same_as<std::expected<From, Error>>;
        }
    class Converter
    {
      public:
        constexpr Converter(Forward forward, Reverse reverse) : m_forward(std::move(forward)), m_reverse(std::move(reverse)) {}

        [[nodiscard]] constexpr auto to(From value) const { return m_forward(value); }
        [[nodiscard]] constexpr auto from(To value) const { return m_reverse(value); }

      private:
        Forward m_forward;// NOLINT(cppcoreguidelines-avoid-const-or-ref-data-members): Preserve the specified functor type.
        Reverse m_reverse;// NOLINT(cppcoreguidelines-avoid-const-or-ref-data-members): Preserve the specified functor type.
    };

    template<auto Factory> struct ForwardConversion
    {
        template<typename Source, typename... Args>
            requires requires(Source value, Args &&...args) { Factory(std::forward<Args>(args)...).to(value); }
        [[nodiscard]] static constexpr auto convert(Source value, Args &&...args)
        { return Factory(std::forward<Args>(args)...).to(value); }
    };

    template<auto Factory> struct ReverseConversion
    {
        template<typename Source, typename... Args>
            requires requires(Source value, Args &&...args) { Factory(std::forward<Args>(args)...).from(value); }
        [[nodiscard]] static constexpr auto convert(Source value, Args &&...args)
        { return Factory(std::forward<Args>(args)...).from(value); }
    };

    template<auto Function> struct DirectConversion
    {
        template<typename Source, typename... Args>
            requires requires(Source value, Args &&...args) { Function(value, std::forward<Args>(args)...); }
        [[nodiscard]] static constexpr auto convert(Source value, Args &&...args) noexcept(noexcept(Function(value, std::forward<Args>(args)...)))
        { return Function(value, std::forward<Args>(args)...); }
    };

}// namespace conversion

}// namespace myproject::units
