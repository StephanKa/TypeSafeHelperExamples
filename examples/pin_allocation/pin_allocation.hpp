#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>

namespace pin_allocation {

enum class Signal { Usart1Tx, I2c1Scl };

struct Pin
{
    char m_port;
    std::uint8_t m_number;

    bool operator==(const Pin &) const = default;
};

struct Use
{
    Pin m_pin;
    Signal m_signal;
};

struct PinFunction
{
    Pin m_pin;
    Signal m_signal;
    std::uint8_t m_alternateFunction;
};

template<std::size_t ChipSize, std::size_t BoardSize> consteval bool valid(const std::array<PinFunction, ChipSize> &chip, const std::array<Use, BoardSize> &board)
{
    for (std::size_t i = 0; i < board.size(); ++i) {
        const auto &use = board[i];
        if (std::ranges::none_of(chip, [&](const PinFunction &function) { return function.m_pin == use.m_pin && function.m_signal == use.m_signal; })) { return false; }
        for (std::size_t j = i + 1; j < board.size(); ++j) {
            if (board[j].m_pin == use.m_pin) { return false; }
        }
    }
    return true;
}

}// namespace pin_allocation
