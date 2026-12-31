add_library(
    myproject_validated_configuration
    INTERFACE)
add_library(
    myproject::validated_configuration
    ALIAS
    myproject_validated_configuration)
set_target_properties(
    myproject_validated_configuration
    PROPERTIES EXPORT_NAME
               validated_configuration
               SPDX_LICENSE
               "Unlicense")
target_compile_features(myproject_validated_configuration INTERFACE cxx_std_20)
target_sources(
    myproject_validated_configuration
    INTERFACE FILE_SET
              HEADERS
              BASE_DIRS
              include
              FILES
              include/myproject/validated_configuration.hpp)
