add_library(
    myproject_strong
    INTERFACE)
add_library(
    myproject::strong
    ALIAS
    myproject_strong)
set_target_properties(
    myproject_strong
    PROPERTIES EXPORT_NAME
               strong
               SPDX_LICENSE
               "Unlicense")
target_compile_features(myproject_strong INTERFACE cxx_std_20)
target_sources(
    myproject_strong
    INTERFACE FILE_SET
              HEADERS
              BASE_DIRS
              include
              FILES
              include/myproject/strong.hpp)
