add_library(
    myproject_state_machine
    INTERFACE)
add_library(
    myproject::state_machine
    ALIAS
    myproject_state_machine)
set_target_properties(
    myproject_state_machine
    PROPERTIES EXPORT_NAME
               state_machine
               SPDX_LICENSE
               "Unlicense")
target_compile_features(myproject_state_machine INTERFACE cxx_std_20)
target_sources(
    myproject_state_machine
    INTERFACE FILE_SET
              HEADERS
              BASE_DIRS
              include
              FILES
              include/myproject/state_machine.hpp)
