add_library(
    myproject_execution_context
    INTERFACE)
add_library(
    myproject::execution_context
    ALIAS
    myproject_execution_context)
set_target_properties(
    myproject_execution_context
    PROPERTIES EXPORT_NAME
               execution_context
               SPDX_LICENSE
               "Unlicense")
target_compile_features(myproject_execution_context INTERFACE cxx_std_17)
target_sources(
    myproject_execution_context
    INTERFACE FILE_SET
              HEADERS
              BASE_DIRS
              include
              FILES
              include/myproject/execution_context.hpp)
