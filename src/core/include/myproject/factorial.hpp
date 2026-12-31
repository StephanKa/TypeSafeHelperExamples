#pragma once

namespace myproject {

/**
 * @brief Computes the factorial of an unsigned integer.
 *
 * The function returns 1 for inputs 0 and 1. For larger inputs, it recursively
 * multiplies the input by the factorial of its predecessor.
 *
 * @param number The unsigned integer whose factorial is calculated.
 * @return The computed factorial. If it exceeds the range of `unsigned int`,
 *         unsigned arithmetic wraps modulo 2^N, where N is its number of value
 *         bits.
 */
// Recursive on purpose; the benchmark example compares it with an iterative version.
// NOLINTNEXTLINE(misc-no-recursion)
[[nodiscard]] constexpr unsigned int factorial(unsigned int number) noexcept { return number <= 1 ? 1 : factorial(number - 1) * number; }

}// namespace myproject
