# Download automatically, you can also just copy the conan.cmake file
if(NOT
   EXISTS
   "${CMAKE_BINARY_DIR}/conan.cmake")
    message(STATUS "Downloading conan.cmake from https://github.com/conan-io/cmake-conan")
    file(
        DOWNLOAD
        "https://raw.githubusercontent.com/conan-io/cmake-conan/develop2/conan_provider.cmake"
        "${CMAKE_BINARY_DIR}/conan.cmake"
        TLS_VERIFY ON)
endif()

list(
    APPEND
    CMAKE_MODULE_PATH
    ${CMAKE_BINARY_DIR})
set(CMAKE_PROJECT_TOP_LEVEL_INCLUDES "${CMAKE_BINARY_DIR}/conan.cmake")

# A normal variable shadows cmake-conan's cached "--build=missing" default, so keep it explicit.
if(NOT
   DEFINED
   CONAN_INSTALL_ARGS)
    set(CONAN_INSTALL_ARGS "--build=missing")
endif()

foreach(
    _pair
    IN
    ITEMS          "use_slint:CPP_STARTER_USE_SLINT"
)
    string(
        REPLACE ":"
                ";"
                _pair_list
                "${_pair}")
    list(
        GET
        _pair_list
        0
        _conan_opt)
    list(
        GET
        _pair_list
        1
        _cmake_var)
    if(${_cmake_var})
        list(
            APPEND
            CONAN_INSTALL_ARGS
            "-o"
            "&:${_conan_opt}=True")
    else()
        list(
            APPEND
            CONAN_INSTALL_ARGS
            "-o"
            "&:${_conan_opt}=False")
    endif()
endforeach()
unset(_pair)
unset(_pair_list)
unset(_conan_opt)
unset(_cmake_var)

if(DEFINED
   ENV{GITHUB_ACTIONS}
   AND UNIX
   AND NOT
       APPLE)
    list(
        APPEND
        CONAN_INSTALL_ARGS
        "-c"
        "tools.system.package_manager:mode=install")
    list(
        APPEND
        CONAN_INSTALL_ARGS
        "-c"
        "tools.system.package_manager:sudo=True")
endif()
