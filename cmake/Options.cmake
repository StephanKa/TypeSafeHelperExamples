include(CMakeDependentOption)
cmake_dependent_option(
    ENABLE_BUILD_WITH_TIME_TRACE
    "Enable -ftime-trace to generate time tracing .json files on clang"
    OFF
    "NOT MSVC"
    OFF)

# Very basic PCH example
option(
    ENABLE_PCH
    "Enable Precompiled Headers"
    OFF)

# static analyzers
option(
    ENABLE_CPPCHECK
    "Enable static analysis with cppcheck"
    OFF)
option(
    ENABLE_CLANG_TIDY
    "Enable static analysis with clang-tidy"
    OFF)
option(
    ENABLE_INCLUDE_WHAT_YOU_USE
    "Enable static analysis with include-what-you-use"
    OFF)

# tooling
option(
    ENABLE_CACHE
    "Enable cache if available"
    ON)
option(
    ENABLE_DOXYGEN
    "Enable doxygen doc builds of source"
    OFF)
option(
    ENABLE_CMAKE_INSTRUMENTATION
    "Enable CMake build and test instrumentation"
    OFF)
option(
    ENABLE_SBOM
    "Enable experimental CMake SBOM generation"
    OFF)

# Sanitizers
option(
    ENABLE_SANITIZER_UNDEFINED_BEHAVIOR
    "Enable undefined behavior sanitizer"
    OFF)
option(
    ENABLE_SANITIZER_ADDRESS
    "Enable address sanitizer"
    OFF)
option(
    ENABLE_SANITIZER_LEAK
    "Enable leak sanitizer"
    OFF)

# others
option(
    ENABLE_COVERAGE
    "Enable coverage reporting for gcc/clang"
    OFF)
option(
    ENABLE_IPO
    "Enable Interprocedural Optimization, aka Link Time Optimization (LTO)"
    OFF)
option(
    WARNINGS_AS_ERRORS
    "Treat compiler warnings as errors"
    ON)
option(
    BUILD_SHARED_LIBS
    "Enable compilation of shared libraries"
    OFF)
option(
    ENABLE_TESTING
    "Enable Test Builds"
    ON)

# Sanitizer mutual-exclusion guards
cmake_dependent_option(
    ENABLE_SANITIZER_THREAD
    "Enable thread sanitizer"
    OFF
    "NOT ENABLE_SANITIZER_ADDRESS;NOT ENABLE_SANITIZER_LEAK"
    OFF)
cmake_dependent_option(
    ENABLE_SANITIZER_MEMORY
    "Enable memory sanitizer (Clang only)"
    OFF
    "NOT ENABLE_SANITIZER_ADDRESS;NOT ENABLE_SANITIZER_THREAD;NOT ENABLE_SANITIZER_LEAK"
    OFF)

# Example and test options are declared before project() in ExampleOptions.cmake. This file contains project-wide build
# switches.
