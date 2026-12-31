#include <catch2/catch_all.hpp>
#include <myproject/factorial.hpp>

using myproject::factorial;

TEST_CASE("Factorials are computed with constexpr", "[factorial]")
{
    STATIC_REQUIRE(factorial(0) == 1);
    STATIC_REQUIRE(factorial(1) == 1);
    STATIC_REQUIRE(factorial(2) == 2);
    STATIC_REQUIRE(factorial(3) == 6);
    STATIC_REQUIRE(factorial(10) == 3628800);
}
