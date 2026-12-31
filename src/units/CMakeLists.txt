add_library(
    myproject_units
    INTERFACE)
add_library(
    myproject::units
    ALIAS
    myproject_units)
set_target_properties(
    myproject_units
    PROPERTIES EXPORT_NAME
               units
               SPDX_LICENSE
               "Unlicense")
target_compile_features(myproject_units INTERFACE cxx_std_23)
target_sources(
    myproject_units
    INTERFACE FILE_SET
              HEADERS
              BASE_DIRS
              include
              FILES
              include/myproject/units.hpp
              include/myproject/units/adc.hpp
              include/myproject/units/core.hpp
              include/myproject/units/current.hpp
              include/myproject/units/definitions.hpp
              include/myproject/units/duration.hpp
              include/myproject/units/pwm.hpp
              include/myproject/units/sensor.hpp
              include/myproject/units/temperature.hpp
              include/myproject/units/time.hpp
              include/myproject/units/timer.hpp
              include/myproject/units/voltage.hpp)
