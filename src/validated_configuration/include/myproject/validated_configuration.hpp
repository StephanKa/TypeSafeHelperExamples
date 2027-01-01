#pragma once

#include <cstdint>

namespace myproject::validated_configuration {

struct Config
{
    // Preserve the public member names.
    // NOLINTBEGIN(readability-identifier-naming)
    std::uint32_t m_baud;
    int m_pin;
    // NOLINTEND(readability-identifier-naming)
};

template<bool HasBaud = false, bool HasPin = false> class Builder
{
    template<bool, bool> friend class Builder;

  public:
    constexpr Builder()
        requires(!HasBaud && !HasPin)
    = default;

    [[nodiscard]] constexpr Builder<true, HasPin> baud(std::uint32_t value) const { return Builder<true, HasPin>{ Config{ .m_baud = value, .m_pin = m_config.m_pin } }; }

    [[nodiscard]] constexpr Builder<HasBaud, true> pin(int value) const { return Builder<HasBaud, true>{ Config{ .m_baud = m_config.m_baud, .m_pin = value } }; }

    [[nodiscard]] consteval Config build() const
        requires(HasBaud && HasPin)
    {
        if (m_config.m_baud == 0) { throw "baud must not be zero"; }// NOLINT(bugprone-std-exception-baseclass): Rejects invalid constant evaluation.
        return m_config;
    }

  private:
    explicit constexpr Builder(Config config) : m_config{ config } {}

    Config m_config{};
};

}// namespace myproject::validated_configuration
