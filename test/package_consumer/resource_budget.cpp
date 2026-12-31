#include <concepts>
#include <cstddef>
#include <limits>
#include <myproject/resource_budget.hpp>
#include <tuple>
#include <type_traits>

namespace {
using myproject::resource_budget::Blocks;
using myproject::resource_budget::Bytes;
using myproject::resource_budget::System;
using myproject::resource_budget::TaskRequirements;
using myproject::resource_budget::TaskStorage;

struct Sensor
{
    static constexpr Bytes STACK{ 1024 };
    static constexpr Blocks BLOCKS{ 4 };
};
struct Comms
{
    static constexpr Bytes STACK{ 2048 };
    static constexpr Blocks BLOCKS{ 8 };
};
struct WrongUnits
{
    static constexpr Blocks STACK{ 1 };
    static constexpr Bytes BLOCKS{ 1 };
};
template<typename Left, typename Right>
concept Addable = requires(Left left, Right right) { left + right; };

using App = System<Sensor, Comms>;
using Empty = System<>;
static_assert(TaskRequirements<Sensor>);
static_assert(!TaskRequirements<WrongUnits>);
static_assert(!Addable<Bytes, Blocks>);
static_assert(App::STACK == Bytes{ 3072 });
static_assert(App::BLOCKS == Blocks{ 12 });
static_assert(Empty::STACK == Bytes{ 0 } && Empty::BLOCKS == Blocks{ 0 });
static_assert(std::tuple_size_v<decltype(TaskStorage<Sensor>::m_stack)> == Sensor::STACK.value());
static_assert(alignof(TaskStorage<Sensor>) >= 8);
static_assert(myproject::resource_budget::detail::sumFits(Bytes{ std::numeric_limits<std::size_t>::max() }, Bytes{ 0 }));
static_assert(!myproject::resource_budget::detail::sumFits(Bytes{ std::numeric_limits<std::size_t>::max() }, Bytes{ 1 }));
}// namespace

int main() { return 0; }
