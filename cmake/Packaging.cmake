include(CMakePackageConfigHelpers)

set(_package_cmake_dir "${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}")
set(_package_targets "${PROJECT_NAME}Targets")
set(_package_config "${PROJECT_NAME}Config.cmake")
set(_package_version "${PROJECT_NAME}ConfigVersion.cmake")

install(
    TARGETS myproject_core
            myproject_deadline
            myproject_units
            myproject_execution_context
            myproject_resource_budget
            myproject_persistent_storage
            myproject_validated_configuration
            myproject_typed_flags
            myproject_strong
            myproject_state_machine
            myproject_hardware
    EXPORT "${_package_targets}"
    FILE_SET
    HEADERS
    COMPONENT Development)
install(
    EXPORT "${_package_targets}"
    FILE "${_package_targets}.cmake"
    NAMESPACE "${PROJECT_NAME}::"
    DESTINATION "${_package_cmake_dir}"
    COMPONENT Development)

configure_package_config_file(
    "${PROJECT_SOURCE_DIR}/templates/projectConfig.cmake.in"
    "${PROJECT_BINARY_DIR}/${_package_config}"
    INSTALL_DESTINATION "${_package_cmake_dir}")
write_basic_package_version_file(
    "${PROJECT_BINARY_DIR}/${_package_version}"
    VERSION "${PROJECT_VERSION}"
    COMPATIBILITY SameMinorVersion)

install(
    FILES "${PROJECT_BINARY_DIR}/${_package_config}"
          "${PROJECT_BINARY_DIR}/${_package_version}"
    DESTINATION "${_package_cmake_dir}"
    COMPONENT Development)

export(
    EXPORT "${_package_targets}"
    FILE "${PROJECT_BINARY_DIR}/${_package_targets}.cmake"
    NAMESPACE "${PROJECT_NAME}::")

if(CMAKE_VERSION
   VERSION_GREATER_EQUAL
   4.3)
    install(
        PACKAGE_INFO
        "${PROJECT_NAME}"
        EXPORT
        "${_package_targets}"
        DEFAULT_TARGETS
        core
        VERSION
        "${PROJECT_VERSION}"
        COMPAT_VERSION
        "${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}.0"
        LICENSE
        "Unlicense"
        COMPONENT
        Development)
    export(
        PACKAGE_INFO
        "${PROJECT_NAME}"
        EXPORT "${_package_targets}")
endif()

if(ENABLE_SBOM)
    if(NOT
       DEFINED
       CMAKE_EXPERIMENTAL_GENERATE_SBOM)
        if(CMAKE_VERSION
           VERSION_LESS
           4.4)
            set(CMAKE_EXPERIMENTAL_GENERATE_SBOM "ca494ed3-b261-4205-a01f-603c95e4cae0")
        elseif(
            CMAKE_VERSION
            VERSION_LESS
            4.5)
            set(CMAKE_EXPERIMENTAL_GENERATE_SBOM "2d856d6d-53e8-488b-a17f-d486d2cac317")
        else()
            message(
                FATAL_ERROR
                    "Set CMAKE_EXPERIMENTAL_GENERATE_SBOM to the value documented by this CMake version's Help/dev/experimental.rst"
            )
        endif()
    endif()

    install(
        SBOM
        "${PROJECT_NAME}"
        EXPORTS
        "${_package_targets}"
        LICENSE
        "Unlicense"
        FORMAT
        spdx
        DESTINATION
        "${CMAKE_INSTALL_DATADIR}/sbom")
    export(
        SBOM
        "${PROJECT_NAME}"
        EXPORTS
        "${_package_targets}"
        LICENSE
        "Unlicense"
        FORMAT
        spdx)
endif()

unset(_package_cmake_dir)
unset(_package_targets)
unset(_package_config)
unset(_package_version)
