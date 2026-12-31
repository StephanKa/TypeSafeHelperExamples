find_package(
    Catch2
    REQUIRED)

include(CTest)
include(Catch)

# Discover Catch2 tests and write one JUnit report per executable, named after the test prefix
function(
    add_catch_tests
    target
    prefix)
    catch_discover_tests(
        ${target}
        TEST_PREFIX
        "${prefix}."
        REPORTER
        JUnit
        OUTPUT_DIR
        .
        OUTPUT_PREFIX
        "${prefix}."
        OUTPUT_SUFFIX
        .xml)
endfunction()

add_executable(catch_tests tests.cpp units_tests.cpp execution_context_tests.cpp persistent_storage_tests.cpp
                           validated_configuration_tests.cpp)
target_link_libraries(
    catch_tests
    PRIVATE myproject::project_warnings
            myproject::project_options
            myproject::core
            myproject::units
            myproject::execution_context
            myproject::persistent_storage
            myproject::validated_configuration
            Catch2::Catch2WithMain)
copy_core_runtime(catch_tests)
add_catch_tests(
    catch_tests
    catch_unittests)

# Add a file containing a set of constexpr tests
add_executable(catch_constexpr_tests constexpr_tests.cpp)
target_link_libraries(
    catch_constexpr_tests
    PRIVATE myproject::project_options
            myproject::project_warnings
            myproject::core
            Catch2::Catch2WithMain)
copy_core_runtime(catch_constexpr_tests)
add_catch_tests(
    catch_constexpr_tests
    catch_constexpr)

# Disable the constexpr portion of the test, and build again this allows us to have an executable that we can debug when
# things go wrong with the constexpr testing
add_executable(catch_relaxed_constexpr_tests constexpr_tests.cpp)
target_link_libraries(
    catch_relaxed_constexpr_tests
    PRIVATE myproject::project_options
            myproject::project_warnings
            myproject::core
            Catch2::Catch2WithMain)
copy_core_runtime(catch_relaxed_constexpr_tests)
target_compile_definitions(catch_relaxed_constexpr_tests PRIVATE -DCATCH_CONFIG_RUNTIME_STATIC_REQUIRE)
add_catch_tests(
    catch_relaxed_constexpr_tests
    catch_relaxed_constexpr)
