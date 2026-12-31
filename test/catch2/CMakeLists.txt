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

add_executable(
    catch_tests
    core_tests.cpp
    units_tests.cpp
    execution_context_tests.cpp
    persistent_storage_tests.cpp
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
