#include <catch2/catch_all.hpp>
#include <myproject/version.hpp>

TEST_CASE("Project version is available from the compiled core library", "[version]") { REQUIRE(myproject::version_string() == myproject::Version::String); }
