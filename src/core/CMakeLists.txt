add_library(myproject_core src/version.cpp)
add_library(
    myproject::core
    ALIAS
    myproject_core)
set_target_properties(
    myproject_core
    PROPERTIES EXPORT_NAME
               core
               SPDX_LICENSE
               "Unlicense")
file(
    MAKE_DIRECTORY
    "${CMAKE_CURRENT_BINARY_DIR}/generated/include/myproject")
configure_file(
    "${PROJECT_SOURCE_DIR}/templates/version.hpp.in"
    "${CMAKE_CURRENT_BINARY_DIR}/generated/include/myproject/version.hpp"
    ESCAPE_QUOTES)
include(GenerateExportHeader)
generate_export_header(
    myproject_core
    EXPORT_FILE_NAME
    "${CMAKE_CURRENT_BINARY_DIR}/generated/include/myproject/export.hpp")
target_sources(
    myproject_core
    PUBLIC FILE_SET
           HEADERS
           BASE_DIRS
           include
           "${CMAKE_CURRENT_BINARY_DIR}/generated/include"
           FILES
           include/myproject/factorial.hpp
           "${CMAKE_CURRENT_BINARY_DIR}/generated/include/myproject/version.hpp"
           "${CMAKE_CURRENT_BINARY_DIR}/generated/include/myproject/export.hpp")
target_compile_features(myproject_core PUBLIC cxx_std_17)
if(BUILD_SHARED_LIBS AND WIN32)
    set_target_properties(
        myproject_core
        PROPERTIES RUNTIME_OUTPUT_DIRECTORY
                   "${CMAKE_BINARY_DIR}/src")
endif()
