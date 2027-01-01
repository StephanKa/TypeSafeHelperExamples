#pragma once

#include <array>
#include <concepts>
#include <cstddef>
#include <limits>
#include <myproject/units/core.hpp>
#include <type_traits>

namespace myproject::resource_budget {

using Bytes = units::Quantity<struct BytesTag, std::size_t>;
using Blocks = units::Quantity<struct BlocksTag, std::size_t>;

namespace detail {

    template<typename... Values> [[nodiscard]] consteval bool sumFits(Values... values)
    {
        std::size_t total = 0;
        return ((values.value() <= std::numeric_limits<std::size_t>::max() - total && (total += values.value(), true)) && ...);
    }

}// namespace detail

template<typename Task>
concept TaskRequirements = requires {
    requires std::same_as<std::remove_cv_t<decltype(Task::STACK)>, Bytes>;
    requires std::same_as<std::remove_cv_t<decltype(Task::BLOCKS)>, Blocks>;
};

template<TaskRequirements... Tasks> struct System
{
    static_assert(detail::sumFits(Tasks::STACK...), "stack size sum overflows");
    static_assert(detail::sumFits(Tasks::BLOCKS...), "block count sum overflows");

    static constexpr Bytes STACK{ (std::size_t{ 0 } + ... + Tasks::STACK.value()) };
    static constexpr Blocks BLOCKS{ (std::size_t{ 0 } + ... + Tasks::BLOCKS.value()) };
};

template<TaskRequirements Task> struct TaskStorage
{
    alignas(8) std::array<std::byte, Task::STACK.value()> m_stack{};// NOLINT(readability-identifier-naming): Preserve the public member name.
};

}// namespace myproject::resource_budget
