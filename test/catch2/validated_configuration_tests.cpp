#include <catch2/catch_all.hpp>
#include <cstdint>
#include <limits>
#include <myproject/validated_configuration.hpp>
#include <type_traits>

namespace {
using myproject::validated_configuration::Builder;

template<typename T>
concept Buildable = requires(const T &builder) { builder.build(); };

template<std::uint32_t Baud>
concept ValidBaud = requires { typename std::integral_constant<std::uint32_t, Builder<>{}.baud(Baud).pin(9).build().m_baud>; };

static_assert(!Buildable<Builder<>>);
static_assert(!Buildable<Builder<true, false>>);
static_assert(!Buildable<Builder<false, true>>);
static_assert(Buildable<Builder<true, true>>);
static_assert(!std::is_default_constructible_v<Builder<true, true>>);
static_assert(!ValidBaud<0>);
static_assert(ValidBaud<1>);
static_assert(ValidBaud<std::numeric_limits<std::uint32_t>::max()>);

constexpr auto CONFIG = Builder<>{}.baud(115200).pin(9).build();
constexpr auto REVERSED = Builder<>{}.pin(0).baud(9600).build();
constexpr auto REPLACED = Builder<>{}.baud(0).pin(-1).baud(4800).pin(3).build();
static_assert(CONFIG.m_baud == 115200 && CONFIG.m_pin == 9);
static_assert(REVERSED.m_baud == 9600 && REVERSED.m_pin == 0);
static_assert(REPLACED.m_baud == 4800 && REPLACED.m_pin == 3);
}// namespace

TEST_CASE("Validated configuration retains the configured values", "[validated_configuration]")
{
    REQUIRE(CONFIG.m_baud == 115200);
    REQUIRE(CONFIG.m_pin == 9);
}
