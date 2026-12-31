include(cmake/ExampleOptions.cmake)

set(CPP_STARTER_DEPENDENCY_PROVIDER
    "conan"
    CACHE STRING
          "Dependency provider selected by the active CMake preset")
set_property(
    CACHE CPP_STARTER_DEPENDENCY_PROVIDER
    PROPERTY STRINGS
             conan
             vcpkg)
mark_as_advanced(CPP_STARTER_DEPENDENCY_PROVIDER)

if(CPP_STARTER_DEPENDENCY_PROVIDER
   STREQUAL
   "conan")
    include(cmake/Conan.cmake)
elseif(
    CPP_STARTER_DEPENDENCY_PROVIDER
    STREQUAL
    "vcpkg")
    include(cmake/Vcpkg.cmake)
else()
    message(FATAL_ERROR "Unsupported CPP_STARTER_DEPENDENCY_PROVIDER: ${CPP_STARTER_DEPENDENCY_PROVIDER}")
endif()
