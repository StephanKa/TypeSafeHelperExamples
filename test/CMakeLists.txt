function(
    copy_core_runtime
    target)
    if(BUILD_SHARED_LIBS AND WIN32)
        add_custom_command(
            TARGET ${target}
            POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:myproject_core>" "$<TARGET_FILE_DIR:${target}>"
            VERBATIM)
    endif()
endfunction()

if(CPP_STARTER_USE_CATCH2)
    add_subdirectory(catch2)
endif()

set(_package_test_prefix "${PROJECT_BINARY_DIR}/package-test-prefix")
set(_package_consumer_source "${CMAKE_CURRENT_SOURCE_DIR}/package_consumer")
set(_package_consumer_binary "${PROJECT_BINARY_DIR}/package-consumer")
set(_package_consumer_cmake_args
    -DCMAKE_PREFIX_PATH:PATH=${_package_test_prefix}
    -DCMAKE_BUILD_TYPE:STRING=${CMAKE_BUILD_TYPE}
    -DCMAKE_CXX_COMPILER:FILEPATH=${CMAKE_CXX_COMPILER})

if(CMAKE_GENERATOR_PLATFORM)
    list(
        APPEND
        _package_consumer_cmake_args
        -A
        "${CMAKE_GENERATOR_PLATFORM}")
endif()
if(CMAKE_GENERATOR_TOOLSET)
    list(
        APPEND
        _package_consumer_cmake_args
        -T
        "${CMAKE_GENERATOR_TOOLSET}")
endif()

add_test(NAME package_install COMMAND "${CMAKE_COMMAND}" --install "${PROJECT_BINARY_DIR}" --prefix
                                      "${_package_test_prefix}" --config "$<CONFIG>")
set_tests_properties(
    package_install
    PROPERTIES FIXTURES_SETUP
               package_installed)

function(
    add_package_consumer_test
    name
    force_classic
    expect_cps)
    set(_binary_dir "${_package_consumer_binary}-${name}")
    set(_cmake_args
        ${_package_consumer_cmake_args}
        -DFORCE_CLASSIC:BOOL=${force_classic}
        -DEXPECT_CPS:BOOL=${expect_cps})

    add_test(NAME "package_consumer_${name}_configure" COMMAND "${CMAKE_COMMAND}" -S "${_package_consumer_source}" -B
                                                               "${_binary_dir}" -G "${CMAKE_GENERATOR}" ${_cmake_args})
    set_tests_properties(
        "package_consumer_${name}_configure"
        PROPERTIES FIXTURES_SETUP
                   "package_consumer_${name}_configured"
                   FIXTURES_REQUIRED
                   package_installed)

    add_test(NAME "package_consumer_${name}_build" COMMAND "${CMAKE_COMMAND}" --build "${_binary_dir}" --config
                                                           "$<CONFIG>")
    set_tests_properties(
        "package_consumer_${name}_build"
        PROPERTIES FIXTURES_REQUIRED
                   "package_consumer_${name}_configured")
endfunction()

add_package_consumer_test(
    classic
    TRUE
    FALSE)
if(CMAKE_VERSION
   VERSION_GREATER_EQUAL
   4.3)
    add_package_consumer_test(
        cps
        FALSE
        TRUE)
endif()

if(ENABLE_SBOM)
    add_test(
        NAME package_sbom
        COMMAND
            "${CMAKE_COMMAND}"
            "-DINSTALL_SBOM=${_package_test_prefix}/${CMAKE_INSTALL_DATADIR}/sbom/${PROJECT_NAME}.spdx.json"
            "-DBUILD_SBOM=${PROJECT_BINARY_DIR}/sbom/${PROJECT_NAME}/${PROJECT_NAME}.spdx.json" -P
            "${CMAKE_CURRENT_SOURCE_DIR}/package_sbom_check.cmake")
    set_tests_properties(
        package_sbom
        PROPERTIES FIXTURES_REQUIRED
                   package_installed)
endif()

unset(_package_test_prefix)
unset(_package_consumer_source)
unset(_package_consumer_binary)
unset(_package_consumer_cmake_args)
