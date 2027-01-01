#pragma once

#include <compare>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <type_traits>

namespace myproject::deadline {

template<typename Rep>
concept TickRep = std::unsigned_integral<Rep> && !std::same_as<Rep, bool>;

template<typename Clock, TickRep Rep = std::uint32_t> class Duration
{
  public:
    explicit constexpr Duration(Rep value) noexcept : m_value(value) {}

    [[nodiscard]] constexpr Rep value() const noexcept { return m_value; }

    friend constexpr Duration operator+(Duration left, Duration right) noexcept
    {
        left.m_value += right.m_value;
        return left;
    }

    friend constexpr Duration operator-(Duration left, Duration right) noexcept
    {
        left.m_value -= right.m_value;
        return left;
    }

    constexpr auto operator<=>(const Duration &) const = default;

  private:
    Rep m_value;
};

template<typename Clock, TickRep Rep = std::uint32_t> class Tick
{
  public:
    explicit constexpr Tick(Rep value) noexcept : m_value(value) {}

    [[nodiscard]] constexpr Rep value() const noexcept { return m_value; }

    [[nodiscard]] constexpr bool reached(Tick deadline) const noexcept
    {
        const Rep elapsed = m_value - deadline.m_value;
        constexpr Rep HALF_RANGE = (std::numeric_limits<Rep>::max() / Rep{ 2 }) + Rep{ 1 };
        return elapsed < HALF_RANGE;
    }

    [[nodiscard]] constexpr bool notReached(Tick deadline) const noexcept { return !reached(deadline); }

    [[nodiscard]] constexpr Duration<Clock, Rep> elapsedSince(Tick start) const noexcept { return Duration<Clock, Rep>{ m_value - start.m_value }; }

    [[nodiscard]] constexpr Duration<Clock, Rep> distanceTo(Tick deadline) const noexcept { return Duration<Clock, Rep>{ deadline.m_value - m_value }; }

    [[nodiscard]] friend constexpr Tick operator+(Tick tick, Duration<Clock, Rep> duration) noexcept { return Tick{ static_cast<Rep>(tick.m_value + duration.value()) }; }

    [[nodiscard]] friend constexpr Tick operator+(Duration<Clock, Rep> duration, Tick tick) noexcept { return tick + duration; }

    [[nodiscard]] friend constexpr Tick operator-(Tick tick, Duration<Clock, Rep> duration) noexcept { return Tick{ static_cast<Rep>(tick.m_value - duration.value()) }; }

    [[nodiscard]] friend constexpr Duration<Clock, Rep> operator-(Tick left, Tick right) noexcept { return Duration<Clock, Rep>{ left.m_value - right.m_value }; }

    constexpr auto operator<=>(const Tick &) const = default;

  private:
    Rep m_value;
};

}// namespace myproject::deadline
