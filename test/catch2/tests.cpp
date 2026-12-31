#include <catch2/catch_all.hpp>
#include <myproject/factorial.hpp>
#include <myproject/version.hpp>

using myproject::factorial;

TEST_CASE("Factorials are computed", "[factorial]")
{
    REQUIRE(factorial(0) == 1);
    REQUIRE(factorial(1) == 1);
    REQUIRE(factorial(2) == 2);
    REQUIRE(factorial(3) == 6);
    REQUIRE(factorial(10) == 3628800);
}

TEST_CASE("Project version is available from the compiled core library", "[version]") { REQUIRE(myproject::version_string() == myproject::Version::String); }
