#include <myproject/resource_budget.hpp>

#include <cstddef>

namespace {
using myproject::resource_budget::Blocks;
using myproject::resource_budget::Bytes;
using myproject::resource_budget::System;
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

using App = System<Sensor, Comms>;
static_assert(App::STACK <= Bytes{ std::size_t{ 8 } * 1024 }, "RAM budget exceeded");
static_assert(App::BLOCKS <= Blocks{ 16 }, "pool too small");

TaskStorage<Sensor> sensorMemory;// NOLINT(cppcoreguidelines-avoid-non-const-global-variables): Represents writable task storage.
TaskStorage<Comms> commsMemory;// NOLINT(cppcoreguidelines-avoid-non-const-global-variables): Represents writable task storage.
}// namespace

int main() { return sensorMemory.m_stack.size() == Sensor::STACK.value() && commsMemory.m_stack.size() == Comms::STACK.value() ? 0 : 1; }
