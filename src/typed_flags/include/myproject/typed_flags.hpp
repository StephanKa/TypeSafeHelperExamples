#pragma once

#include <concepts>
#include <cstdint>
#include <type_traits>

namespace myproject::typed_flags {

template<typename Enum>
concept FlagEnum = std::is_enum_v<Enum>;

template<FlagEnum Enum, std::unsigned_integral Storage = std::uint32_t> class Flags
{
  public:
    constexpr Flags() noexcept = default;

    // NOLINTNEXTLINE(cppcoreguidelines-explicit-constructor,misc-explicit-constructor): Allows combining flags with enum values.
    constexpr Flags(Enum flag) noexcept : m_bits{ static_cast<Storage>(flag) } {}

    [[nodiscard]] constexpr Storage bits() const noexcept { return m_bits; }

    [[nodiscard]] constexpr bool has(Enum flag) const noexcept { return (m_bits & static_cast<Storage>(flag)) != Storage{}; }

    [[nodiscard]] constexpr bool hasAll(Flags other) const noexcept { return (m_bits & other.m_bits) == other.m_bits; }

    [[nodiscard]] constexpr bool hasAny(Flags other) const noexcept { return (m_bits & other.m_bits) != Storage{}; }

    [[nodiscard]] constexpr bool none() const noexcept { return m_bits == Storage{}; }

    [[nodiscard]] friend constexpr Flags operator|(Flags left, Flags right) noexcept
    {
        left.m_bits |= right.m_bits;
        return left;
    }

    [[nodiscard]] friend constexpr Flags operator&(Flags left, Flags right) noexcept
    {
        left.m_bits &= right.m_bits;
        return left;
    }

    [[nodiscard]] friend constexpr Flags operator^(Flags left, Flags right) noexcept
    {
        left.m_bits ^= right.m_bits;
        return left;
    }

    [[nodiscard]] friend constexpr Flags operator~(Flags flags) noexcept
    {
        flags.m_bits = ~flags.m_bits;
        return flags;
    }

    constexpr Flags &operator|=(Flags other) noexcept
    {
        m_bits |= other.m_bits;
        return *this;
    }

    constexpr Flags &operator&=(Flags other) noexcept
    {
        m_bits &= other.m_bits;
        return *this;
    }

    constexpr Flags &operator^=(Flags other) noexcept
    {
        m_bits ^= other.m_bits;
        return *this;
    }

    constexpr bool operator==(const Flags &) const = default;

  private:
    Storage m_bits{};
};

}// namespace myproject::typed_flags
