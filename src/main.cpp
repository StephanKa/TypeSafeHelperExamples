#include <docopt/docopt.h>
#include <exception>
#include <functional>
#include <iostream>
#include <map>
#include <myproject/factorial.hpp>
#include <myproject/units.hpp>
#include <myproject/version.hpp>
#include <spdlog/spdlog.h>
#include <string>

static constexpr auto USAGE =
  R"(Naval Fate.

    Usage:
          naval_fate ship new <name>...
          naval_fate ship <name> move <x> <y> [--speed=<kn>]
          naval_fate ship shoot <x> <y>
          naval_fate mine (set|remove) <x> <y> [--moored | --drifting]
          naval_fate (-h | --help)
          naval_fate --version
 Options:
          -h --help     Show this screen.
          --version     Show version.
          --speed=<kn>  Speed in knots [default: 10].
          --moored      Moored (anchored) mine.
          --drifting    Drifting mine.
)";

int main(int argc, const char **argv)
{
    try {
        fmt::print(R"(Version
    Major {}
    Minor {}
    Patch {}
    Git Hash {}
)",
          myproject::Version::Major,
          myproject::Version::Minor,
          myproject::Version::Patch,
          myproject::Version::GitHash);

        const std::map<std::string, docopt::value> args = docopt::docopt(USAGE,
          { std::next(argv), std::next(argv, argc) },
          true,// show help if requested
          "Naval Fate 2.0");// version string

        for (auto const &arg : args) {
            fmt::print(R"(
{} {}
)",
              arg.first,
              arg.second.asString());
        }

        // Use the default logger (stdout, multi-threaded, colored)
        spdlog::info("Hello, {}!", "World");

        constexpr unsigned int FACTORIAL_INPUT = 5;
        spdlog::info("{}! = {}", FACTORIAL_INPUT, myproject::factorial(FACTORIAL_INPUT));

        namespace units = myproject::units;
        constexpr units::adc::Config ADC_CONFIG{ units::AdcCount{ 4095 }, units::Millivolt{ 3300 } };
        constexpr units::AdcCount SAMPLE{ 2048 };
        const auto voltage = SAMPLE.conv(units::ToMillivolts{}, ADC_CONFIG);
        if (!voltage) {
            spdlog::error("ADC to voltage conversion failed");
            return 1;
        }
        const auto count = voltage->conv(units::ToAdc{}, ADC_CONFIG);
        if (!count) {
            spdlog::error("Voltage to ADC conversion failed");
            return 1;
        }
        const auto volts = voltage->conv(units::ToVolts{});
        if (!volts) {
            spdlog::error("Millivolts to volts conversion failed");
            return 1;
        }
        constexpr units::sensor::Config SENSOR_CONFIG{ units::Millivolt{ 1600 }, 2, 1 };
        const auto current = voltage->conv(units::ToMilliamps{}, SENSOR_CONFIG);
        if (!current) {
            spdlog::error("Voltage to current conversion failed");
            return 1;
        }
        spdlog::info("ADC sample: {} counts = {} mV = {} V = {} mA; converted back: {} counts", SAMPLE.value(), voltage->value(), volts->value(), current->value(), count->value());

        constexpr units::timer::Config TIMER_CONFIG{ 2'000'000 };
        const auto duration = units::TimerTick{ 42'000 }.conv(units::ToMicroseconds{}, TIMER_CONFIG);
        if (!duration) {
            spdlog::error("Timer tick conversion failed");
            return 1;
        }
        spdlog::info("Timer: 42000 ticks = {} us", duration->value());

        constexpr units::pwm::Config PWM_CONFIG{ units::PwmCount{ 1023 } };
        const auto duty = units::PwmCount{ 512 }.conv(units::ToDutyCycle{}, PWM_CONFIG);
        if (!duty) {
            spdlog::error("PWM conversion failed");
            return 1;
        }
        spdlog::info("PWM: 512 counts = {} basis points", duty->value());

        const auto temperature = units::Celsius{ 25.0 }.conv(units::ToFahrenheit{});
        if (!temperature) {
            spdlog::error("Temperature conversion failed");
            return 1;
        }
        spdlog::info("Temperature: 25 C = {} F", temperature->value());

        const auto microseconds = units::Millisecond{ 2 }.conv(units::ToMicroseconds{});
        if (!microseconds) {
            spdlog::error("Duration conversion failed");
            return 1;
        }
        spdlog::info("Duration: 2 ms = {} us", microseconds->value());

        fmt::print("Hello, from {}\n", "{fmt}");
    } catch (const std::exception &e) {
        spdlog::error("Unhandled exception: {}", e.what());
        return 1;
    }
    return 0;
}
