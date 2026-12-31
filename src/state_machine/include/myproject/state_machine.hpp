#pragma once

#include <array>
#include <cstddef>
#include <optional>
#include <type_traits>

namespace myproject::state_machine {

template<typename State, typename Event> struct Transition
{
    State m_from;
    Event m_event;
    State m_to;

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
    seen[initialIndex] = true;
    bool changed = true;
    while (changed) {
        changed = false;
        for (const auto &row : table) {
            const auto from = static_cast<std::size_t>(row.m_from);
            const auto to = static_cast<std::size_t>(row.m_to);
            if (from < seen.size() && to < seen.size() && seen[from] && !seen[to]) {
                seen[to] = true;
                changed = true;
            }
        }
    }
    for (bool stateSeen : seen) {
        if (!stateSeen) { return false; }
    }
    return true;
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
