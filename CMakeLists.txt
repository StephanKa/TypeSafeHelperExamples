cmake_minimum_required(VERSION 4.0.0)

# Must be set before project() for the selected dependency provider.
include(cmake/DependencyProvider.cmake)

# Disable GNU extensions — avoids conflicts between -Wpedantic and -std=c++20 vs -std=gnu++20 when building with PCH
# enabled
set(CMAKE_CXX_EXTENSIONS OFF)

project(
    myproject
    LANGUAGES C
              CXX
    VERSION 0.0.1
    DESCRIPTION "Modern C++ example project"
    HOMEPAGE_URL "https://github.com/StephanKa/TypeSafeHelperExamples")

include(cmake/ProjectSettings.cmake)
include(cmake/Options.cmake)

if(ENABLE_SBOM
   AND CMAKE_VERSION
       VERSION_LESS
       4.3)
    message(FATAL_ERROR "ENABLE_SBOM requires CMake 4.3 or newer")
endif()

# Find Python interpreter for code formatting scripts
find_package(
    Python3
    COMPONENTS Interpreter
    REQUIRED)
set(Python_EXECUTABLE ${Python3_EXECUTABLE})

include(cmake/BuildingConfig.cmake)
setup_multi_config()

include(cmake/StandardProjectSettings.cmake)
include(cmake/PreventInSourceBuilds.cmake)
include(cmake/CodeFormat.cmake)
include(cmake/InterproceduralOptimization.cmake)
enable_ipo()

# Fetch git hash information for configure version template file
include(cmake/GitInformation.cmake)
get_git_hash()

# Link this 'library' to set the c++ standard / compile-time options requested
add_library(
    project_options
    INTERFACE)
add_library(
    ${PROJECT_NAME}::project_options
    ALIAS
    project_options)
target_compile_features(project_options INTERFACE cxx_std_${CMAKE_CXX_STANDARD})

# Apply -ftime-trace for build profiling (Clang only)
if(ENABLE_BUILD_WITH_TIME_TRACE)
    target_compile_options(project_options INTERFACE -ftime-trace)
endif()

# Link this 'library' to use the warnings specified in CompilerWarnings.cmake
add_library(
    project_warnings
    INTERFACE)
add_library(
    ${PROJECT_NAME}::project_warnings
    ALIAS
    project_warnings)

# enable cache system
include(cmake/Cache.cmake)

# standard compiler warnings
include(cmake/CompilerWarnings.cmake)
set_project_warnings(project_warnings)

# sanitizer options if supported by compiler
include(cmake/Sanitizers.cmake)
enable_sanitizers(project_options)

# enable doxygen
include(cmake/Doxygen.cmake)
enable_doxygen()

# allow for static analysis options
include(cmake/StaticAnalyzers.cmake)

# enable build instrumentation
include(cmake/Instrumentation.cmake)
enable_cmake_instrumentation()

# enable precompiled headers
include(cmake/PrecompiledHeader.cmake)
enable_pch()

include(GNUInstallDirs)

if(ENABLE_TESTING
   AND NOT
       CMAKE_CROSSCOMPILING)
    enable_testing()
endif()

add_subdirectory(src)

# Cross builds do not create myproject_core.
if(NOT
   CMAKE_CROSSCOMPILING)
    include(cmake/Packaging.cmake)
endif()

if(NOT
   DEFINED
   CPACK_GENERATOR)
    if(WIN32)
        set(CPACK_GENERATOR ZIP)
    else()
        set(CPACK_GENERATOR TGZ)
    endif()
endif()
set(CPACK_RESOURCE_FILE_LICENSE "${PROJECT_SOURCE_DIR}/LICENSE")
include(CPack)

if(CMAKE_CROSSCOMPILING)
    message(STATUS "Tests are not built for cross-compilation targets")
    return()
endif()

if(ENABLE_TESTING)
    message(STATUS "Building Tests. Be sure to check out test/constexpr_tests for constexpr testing")
    add_subdirectory(test)
endif()
