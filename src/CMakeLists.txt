# Cross-compiling builds only the embedded example
if(CMAKE_CROSSCOMPILING)
    if(CPP_STARTER_USE_EMBEDDED_TOOLCHAIN)
        message(STATUS "Using Embedded Toolchain")
        add_subdirectory(embedded)
    endif()
    return()
endif()

add_subdirectory(core)
add_subdirectory(deadline)
add_subdirectory(units)
add_subdirectory(execution_context)
add_subdirectory(resource_budget)
add_subdirectory(persistent_storage)
add_subdirectory(validated_configuration)
add_subdirectory(typed_flags)
add_subdirectory(strong)
add_subdirectory(state_machine)
add_subdirectory(hardware)

add_executable(physical_units_example "${PROJECT_SOURCE_DIR}/examples/physical_units/main.cpp")
target_link_libraries(
    physical_units_example
    PRIVATE myproject::units
            myproject::project_warnings)
if(ENABLE_TESTING)
    add_test(NAME example.physical_units COMMAND physical_units_example)
endif()

add_executable(execution_context_example "${PROJECT_SOURCE_DIR}/examples/execution_context/main.cpp")
target_link_libraries(
    execution_context_example
    PRIVATE myproject::execution_context
            myproject::project_warnings)
if(ENABLE_TESTING)
    add_test(NAME example.execution_context COMMAND execution_context_example)
endif()

add_executable(resource_budget_example "${PROJECT_SOURCE_DIR}/examples/resource_budget/main.cpp")
target_link_libraries(
    resource_budget_example
    PRIVATE myproject::resource_budget
            myproject::project_warnings)
if(ENABLE_TESTING)
    add_test(NAME example.resource_budget COMMAND resource_budget_example)
endif()

add_executable(pin_allocation_example "${PROJECT_SOURCE_DIR}/examples/pin_allocation/main.cpp")
target_compile_features(pin_allocation_example PRIVATE cxx_std_20)
target_link_libraries(pin_allocation_example PRIVATE myproject::project_warnings)
if(ENABLE_TESTING)
    add_test(NAME example.pin_allocation COMMAND pin_allocation_example)
endif()

add_executable(persistent_storage_example "${PROJECT_SOURCE_DIR}/examples/persistent_storage/main.cpp")
target_link_libraries(
    persistent_storage_example
    PRIVATE myproject::persistent_storage
            myproject::project_warnings)
if(ENABLE_TESTING)
    add_test(NAME example.persistent_storage COMMAND persistent_storage_example)
endif()

add_executable(validated_configuration_example "${PROJECT_SOURCE_DIR}/examples/validated_configuration/main.cpp")
target_link_libraries(
    validated_configuration_example
    PRIVATE myproject::validated_configuration
            myproject::project_warnings)
if(ENABLE_TESTING)
    add_test(NAME example.validated_configuration COMMAND validated_configuration_example)
endif()

add_executable(type_safe_helpers_example "${PROJECT_SOURCE_DIR}/examples/type_safe_helpers/main.cpp")
target_compile_features(type_safe_helpers_example PRIVATE cxx_std_20)
target_link_libraries(
    type_safe_helpers_example
    PRIVATE myproject::deadline
            myproject::typed_flags
            myproject::strong
            myproject::state_machine
            myproject::hardware
            myproject::project_warnings)
if(ENABLE_TESTING)
    add_test(NAME example.type_safe_helpers COMMAND type_safe_helpers_example)
endif()

# Optional examples as "<subdirectory>:<option>" pairs
# cmake-format: off
foreach(_example IN ITEMS
    "slint:CPP_STARTER_USE_SLINT"
)
# cmake-format: on
    string(
        REPLACE ":"
                ";"
                _example_pair
                "${_example}")
    list(
        GET
        _example_pair
        0
        _example_dir)
    list(
        GET
        _example_pair
        1
        _example_option)
    if(${_example_option})
        message(STATUS "Using example: ${_example_dir}")
        add_subdirectory(${_example_dir})
    endif()
endforeach()
unset(_example)
unset(_example_pair)
unset(_example_dir)
unset(_example_option)
