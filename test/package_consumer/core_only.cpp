#include <myproject/units/core.hpp>

namespace core_header_test {
struct ToValue
{
};
using Distance = myproject::units::Quantity<struct DistanceTag>;
}// namespace core_header_test

template<> struct myproject::units::conversion::QuantityConversion<core_header_test::Distance, core_header_test::ToValue>
{
    [[nodiscard]] static constexpr auto convert(core_header_test::Distance value) { return value.value(); }
};

static_assert(core_header_test::Distance{ 42 }.conv(core_header_test::ToValue{}) == 42);
static_assert(myproject::units::detail::scale<core_header_test::Distance>(21, 2, 1) == core_header_test::Distance{ 42 });
static_assert(myproject::units::detail::scale<core_header_test::Distance>(1, 1, 0).error() == myproject::units::ConversionError::invalidScale);
