add_library(
    myproject_persistent_storage
    INTERFACE)
add_library(
    myproject::persistent_storage
    ALIAS
    myproject_persistent_storage)
set_target_properties(
    myproject_persistent_storage
    PROPERTIES EXPORT_NAME
               persistent_storage
               SPDX_LICENSE
               "Unlicense")
target_compile_features(myproject_persistent_storage INTERFACE cxx_std_20)
target_sources(
    myproject_persistent_storage
    INTERFACE FILE_SET
              HEADERS
              BASE_DIRS
              include
              FILES
              include/myproject/persistent_storage.hpp)
