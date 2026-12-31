add_library(
    myproject_resource_budget
    INTERFACE)
add_library(
    myproject::resource_budget
    ALIAS
    myproject_resource_budget)
set_target_properties(
    myproject_resource_budget
    PROPERTIES EXPORT_NAME
               resource_budget
               SPDX_LICENSE
               "Unlicense")
target_link_libraries(myproject_resource_budget INTERFACE myproject::units)
target_sources(
    myproject_resource_budget
    INTERFACE FILE_SET
              HEADERS
              BASE_DIRS
              include
              FILES
              include/myproject/resource_budget.hpp)
