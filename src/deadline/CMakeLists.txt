add_library(
    myproject_deadline
    INTERFACE)
add_library(
    myproject::deadline
    ALIAS
    myproject_deadline)
set_target_properties(
    myproject_deadline
    PROPERTIES EXPORT_NAME
               deadline
               SPDX_LICENSE
               "Unlicense")
target_compile_features(myproject_deadline INTERFACE cxx_std_20)
target_sources(
    myproject_deadline
    INTERFACE FILE_SET
              HEADERS
              BASE_DIRS
              include
              FILES
              include/myproject/deadline.hpp)
