#include "pin_allocation.hpp"
#include "stm32f205vg.hpp"

#include <array>

namespace {
using pin_allocation::PinFunction;
using pin_allocation::Signal;
using pin_allocation::Use;
using pin_allocation::valid;
using pin_allocation::STM32F205VG;

constexpr std::array BOARD{ Use{ .m_pin = { .m_port = 'A', .m_number = 9 }, .m_signal = Signal::Usart1Tx },
    Use{ .m_pin = { .m_port = 'B', .m_number = 6 }, .m_signal = Signal::I2c1Scl } };
constexpr std::array ALTERNATIVE_BOARD{ Use{ .m_pin = { .m_port = 'B', .m_number = 6 }, .m_signal = Signal::Usart1Tx },
    Use{ .m_pin = { .m_port = 'B', .m_number = 8 }, .m_signal = Signal::I2c1Scl } };
constexpr std::array INVALID_FUNCTION{ Use{ .m_pin = { .m_port = 'A', .m_number = 9 }, .m_signal = Signal::I2c1Scl } };
constexpr std::array UNKNOWN_PIN{ Use{ .m_pin = { .m_port = 'A', .m_number = 0 }, .m_signal = Signal::Usart1Tx } };
constexpr std::array DOUBLE_BOOKED{ Use{ .m_pin = { .m_port = 'B', .m_number = 6 }, .m_signal = Signal::Usart1Tx },
    Use{ .m_pin = { .m_port = 'B', .m_number = 6 }, .m_signal = Signal::I2c1Scl } };

static_assert(valid(STM32F205VG, BOARD), "invalid board description");
static_assert(valid(STM32F205VG, ALTERNATIVE_BOARD));
static_assert(!valid(STM32F205VG, INVALID_FUNCTION));
static_assert(!valid(STM32F205VG, UNKNOWN_PIN));
static_assert(!valid(STM32F205VG, DOUBLE_BOOKED));
static_assert(valid(STM32F205VG, std::array<Use, 0>{}));
static_assert(!valid(std::array<PinFunction, 0>{}, BOARD));
}// namespace

int main() {}
