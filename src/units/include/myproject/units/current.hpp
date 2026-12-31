#pragma once

#include <cstdint>
#include <myproject/units/core.hpp>

namespace myproject::units {

namespace current {
    using Milliampere = Quantity<struct MilliampereTag, std::int32_t>;
}// namespace current

using MilliampereTag = current::MilliampereTag;
using Milliampere = current::Milliampere;

struct ToMilliamps
{
};

}// namespace myproject::units
