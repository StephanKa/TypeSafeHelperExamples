#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <optional>
#include <type_traits>

namespace myproject::state_machine {

template<typename State, typename Event> struct Transition
{
    // Preserve the public member names.
    // NOLINTBEGIN(readability-identifier-naming)
    State m_from;
    Event m_event;
    State m_to;
    // NOLINTEND(readability-identifier-naming)

    constexpr bool operator==(const Transition &) const = default;
};

template<typename State, typename Event, std::size_t StateCount, std::size_t EventCount, std::size_t RowCount>
consteval bool complete(const std::array<Transition<State, Event>, RowCount> &table) noexcept
{
    for (std::size_t state = 0; state < StateCount; ++state) {
        for (std::size_t event = 0; event < EventCount; ++event) {
            std::size_t matches = 0;
            for (const auto &row : table) {
                if (row.m_from == static_cast<State>(state) && row.m_event == static_cast<Event>(event)) { ++matches; }
            }
            if (matches != 1) { return false; }
        }
    }
    return true;
}

template<typename State, typename Event, std::size_t StateCount, std::size_t RowCount>
consteval bool reachable(State initial, const std::array<Transition<State, Event>, RowCount> &table) noexcept
{
    const auto initialIndex = static_cast<std::size_t>(initial);
    if (initialIndex >= StateCount) { return false; }
    std::array<bool, StateCount> seen{};
    seen.at(initialIndex) = true;
    bool changed = true;
    while (changed) {
        changed = false;
        for (const auto &row : table) {
            const auto from = static_cast<std::size_t>(row.m_from);
            const auto destination = static_cast<std::size_t>(row.m_to);
            if (from < seen.size() && destination < seen.size() && seen.at(from) && !seen.at(destination)) {
                seen.at(destination) = true;
                changed = true;
            }
        }
    }
    return std::ranges::all_of(seen, [](bool stateSeen) { return stateSeen; });
}

template<typename State, typename Event, std::size_t RowCount>
constexpr std::optional<State> transition(const std::array<Transition<State, Event>, RowCount> &table, State from, Event event) noexcept
{
    for (const auto &row : table) {
        if (row.m_from == from && row.m_event == event) { return row.m_to; }
    }
    return std::nullopt;
}

}// namespace myproject::state_machine
