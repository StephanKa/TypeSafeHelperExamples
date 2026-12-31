#pragma once

#include <myproject/units/core.hpp>

namespace myproject::units {

namespace time {
    using TimerTick = Quantity<struct TimerTickTag>;
    using Millisecond = Quantity<struct MillisecondTag>;
    using Microsecond = Quantity<struct MicrosecondTag>;
}// namespace time

using TimerTickTag = time::TimerTickTag;
using MillisecondTag = time::MillisecondTag;
using MicrosecondTag = time::MicrosecondTag;
using TimerTick = time::TimerTick;
using Millisecond = time::Millisecond;
using Microsecond = time::Microsecond;

struct ToTicks
{
};

struct ToMicroseconds
{
};

struct ToMilliseconds
{
};

}// namespace myproject::units
