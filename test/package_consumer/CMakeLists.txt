cmake_minimum_required(VERSION 4.0.0)
project(package_consumer LANGUAGES CXX)

if(FORCE_CLASSIC)
    find_package(
        myproject
        0.0.0
        CONFIGS
        myprojectConfig.cmake
        REQUIRED)
else()
    find_package(
        myproject
        0.0.0
        REQUIRED)
endif()

if(EXPECT_CPS
   AND NOT
       myproject_CONFIG
       MATCHES
       "\\.cps$")
    message(FATAL_ERROR "Expected CPS package, found: ${myproject_CONFIG}")
endif()

add_executable(
    package_consumer
    main.cpp
    core_only.cpp
    definitions_only.cpp
    adc_only.cpp
    current_only.cpp
    duration_only.cpp
    mixed_headers.cpp
    pwm_only.cpp
    sensor_only.cpp
    temperature_only.cpp
    time_only.cpp
    timer_only.cpp
    voltage_only.cpp)
target_link_libraries(
    package_consumer
    PRIVATE myproject::core
            myproject::units)

add_executable(execution_context_consumer execution_context.cpp)
set_target_properties(
    execution_context_consumer
    PROPERTIES CXX_STANDARD
               17
               CXX_STANDARD_REQUIRED
               YES
               CXX_EXTENSIONS
               NO)
target_link_libraries(execution_context_consumer PRIVATE myproject::execution_context)

add_executable(resource_budget_consumer resource_budget.cpp)
target_link_libraries(resource_budget_consumer PRIVATE myproject::resource_budget)

add_executable(persistent_storage_consumer persistent_storage.cpp)
target_link_libraries(persistent_storage_consumer PRIVATE myproject::persistent_storage)

add_executable(validated_configuration_consumer validated_configuration.cpp)
target_link_libraries(validated_configuration_consumer PRIVATE myproject::validated_configuration)

add_executable(type_safe_helpers_consumer type_safe_helpers.cpp)
target_compile_features(type_safe_helpers_consumer PRIVATE cxx_std_20)
target_link_libraries(
    type_safe_helpers_consumer
    PRIVATE myproject::deadline
            myproject::typed_flags
            myproject::strong
            myproject::state_machine
            myproject::hardware)
