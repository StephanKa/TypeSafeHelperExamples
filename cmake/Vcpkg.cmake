if(NOT
   DEFINED
   ENV{VCPKG_ROOT}
   OR "$ENV{VCPKG_ROOT}"
      STREQUAL
      "")
    message(FATAL_ERROR "VCPKG_ROOT must point to an existing vcpkg checkout")
endif()

set(_vcpkg_toolchain "${CMAKE_TOOLCHAIN_FILE}")
string(
    TOLOWER "${_vcpkg_toolchain}"
            _vcpkg_toolchain_lower)
if(NOT
   _vcpkg_toolchain_lower
   MATCHES
   "[/\\\\]scripts[/\\\\]buildsystems[/\\\\]vcpkg\\.cmake$")
    message(FATAL_ERROR "The vcpkg preset must set CMAKE_TOOLCHAIN_FILE to VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake")
endif()

set(_vcpkg_manifest_features)
if(CPP_STARTER_USE_EMBEDDED_TOOLCHAIN)
    list(
        APPEND
        _vcpkg_manifest_features
        embedded)
else()
    list(
        APPEND
        _vcpkg_manifest_features
        desktop)
endif()

foreach(
    _feature_pair
    IN
    ITEMS "slint:CPP_STARTER_USE_SLINT")
    string(
        REPLACE ":"
                ";"
                _feature_pair_list
                "${_feature_pair}")
    list(
        GET
        _feature_pair_list
        0
        _vcpkg_feature)
    list(
        GET
        _feature_pair_list
        1
        _cmake_option)
    if(${_cmake_option})
        list(
            APPEND
            _vcpkg_manifest_features
            "${_vcpkg_feature}")
    endif()
endforeach()

if(NOT
   CPP_STARTER_USE_EMBEDDED_TOOLCHAIN)
    foreach(
        _test_pair
        IN
        ITEMS "tests-catch2:CPP_STARTER_USE_CATCH2")
        string(
            REPLACE ":"
                    ";"
                    _test_pair_list
                    "${_test_pair}")
        list(
            GET
            _test_pair_list
            0
            _vcpkg_test_feature)
        list(
            GET
            _test_pair_list
            1
            _test_option)
        if(${_test_option})
            list(
                APPEND
                _vcpkg_manifest_features
                "${_vcpkg_test_feature}")
        endif()
    endforeach()
endif()

set(VCPKG_MANIFEST_FEATURES "${_vcpkg_manifest_features}")
unset(_feature_pair)
unset(_feature_pair_list)
unset(_vcpkg_feature)
unset(_cmake_option)
unset(_vcpkg_manifest_features)
unset(_vcpkg_toolchain)
unset(_vcpkg_toolchain_lower)
unset(_test_pair)
unset(_test_pair_list)
unset(_vcpkg_test_feature)
unset(_test_option)

