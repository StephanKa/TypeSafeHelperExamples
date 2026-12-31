add_library(
    myproject_hardware
    INTERFACE)
add_library(
    myproject::hardware
    ALIAS
    myproject_hardware)
set_target_properties(
    myproject_hardware
    PROPERTIES EXPORT_NAME
               hardware
               SPDX_LICENSE
               "Unlicense")
target_compile_features(myproject_hardware INTERFACE cxx_std_20)
target_sources(
    myproject_hardware
    INTERFACE FILE_SET
              HEADERS
              BASE_DIRS
              include
              FILES
              include/myproject/hardware.hpp)
