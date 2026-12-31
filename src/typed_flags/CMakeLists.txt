add_library(
    myproject_typed_flags
    INTERFACE)
add_library(
    myproject::typed_flags
    ALIAS
    myproject_typed_flags)
set_target_properties(
    myproject_typed_flags
    PROPERTIES EXPORT_NAME
               typed_flags
               SPDX_LICENSE
               "Unlicense")
target_compile_features(myproject_typed_flags INTERFACE cxx_std_20)
target_sources(
    myproject_typed_flags
    INTERFACE FILE_SET
              HEADERS
              BASE_DIRS
              include
              FILES
              include/myproject/typed_flags.hpp)
