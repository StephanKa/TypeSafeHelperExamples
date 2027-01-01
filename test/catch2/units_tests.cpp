#include <catch2/catch_all.hpp>
#include <compare>
#include <concepts>
#include <cstdint>
#include <expected>
#include <limits>
#include <myproject/units.hpp>
#include <type_traits>
#include <utility>

namespace {
namespace registry_test {
    struct ToValue
    {
    };
    using Distance = myproject::units::Quantity<struct DistanceTag>;
}// namespace registry_test
}// namespace

template<> struct myproject::units::conversion::QuantityConversion<registry_test::Distance, registry_test::ToValue>
{
    [[nodiscard]] static constexpr std::expected<std::uint32_t, myproject::units::ConversionError> convert(registry_test::Distance value) { return value.value(); }
};

namespace {
namespace units = myproject::units;
using myproject::units::AdcCount;
using myproject::units::Celsius;
using myproject::units::ConversionError;
using myproject::units::DutyCycle;
using myproject::units::Fahrenheit;
using myproject::units::Microsecond;
using myproject::units::Milliampere;
using myproject::units::Millisecond;
using myproject::units::Millivolt;
using myproject::units::PwmCount;
using myproject::units::Quantity;
using myproject::units::QuantityRep;
using myproject::units::TimerTick;
using myproject::units::adc::makeConverter;
using myproject::units::conversion::Converter;

template<typename Left, typename Right>
concept Addable = requires(Left left, Right right) { left + right; };

template<typename Left, typename Right>
concept Subtractable = requires(Left left, Right right) { left - right; };

template<typename Left, typename Right>
concept Multipliable = requires(Left left, Right right) { left * right; };

template<typename Left, typename Right>
concept Dividable = requires(Left left, Right right) { left / right; };

template<typename Left, typename Right>
concept BitwiseCombinable = requires(Left left, Right right) {
    left & right;
    left | right;
    left ^ right;
};

template<typename Value>
concept BitwiseComplementable = requires(Value value) { ~value; };

template<typename Value, typename Shift>
concept Shiftable = requires(Value value, Shift shift) {
    value << shift;
    value >> shift;
};

template<typename Left, typename Right>
concept Comparable = requires(Left left, Right right) {
    left == right;
    left < right;
};

template<typename Value, typename C>
concept CanConvertForward = requires(const Value &value, const C &converter) { value.convertForward(converter); };

template<typename Value, typename C>
concept CanConvertReverse = requires(const Value &value, const C &converter) { value.convertReverse(converter); };

template<typename Value, typename Tag, typename... Args>
concept CanConvertRegistered = requires(const Value &value, Tag tag, Args &&...args) { value.conv(tag, std::forward<Args>(args)...); };

template<typename Adapter, typename Value, typename... Args>
concept CanUseConversionAdapter = requires(Value value, Args &&...args) { Adapter::convert(value, std::forward<Args>(args)...); };

struct MissingSensor
{
};
struct NonEmptyTag
{
    int value;
};

using Tick = Quantity<struct TickTag, std::uint16_t>;
using Temperature = Quantity<struct TemperatureTag, std::int32_t>;
using Volt = Quantity<struct UnrelatedVoltTag, double>;
using ScaledVolt = Quantity<struct ScaledVoltTag, double>;

template<typename Forward, typename Reverse>
concept AdcConverter = requires { typename Converter<AdcCount, Millivolt, Forward, Reverse>; };

constexpr auto FORWARD = [](AdcCount) -> std::expected<Millivolt, ConversionError> { return Millivolt{ 0 }; };
constexpr auto REVERSE = [](Millivolt) -> std::expected<AdcCount, ConversionError> { return AdcCount{ 0 }; };
constexpr auto ADC_CONVERTER = makeConverter(AdcCount{ 4095 }, Millivolt{ 3300 });
constexpr auto SENSOR_CONVERTER = myproject::units::sensor::makeConverter(Millivolt{ 1650 }, 2, 1);
constexpr myproject::units::adc::Config ADC_CONFIG{ .maximum = AdcCount{ 4095 }, .reference = Millivolt{ 3300 } };
constexpr myproject::units::sensor::Config SENSOR_CONFIG{ .offset = Millivolt{ 1650 }, .numerator = 2, .denominator = 1 };
constexpr myproject::units::timer::Config TIMER_CONFIG{ 2'000'000 };
constexpr myproject::units::pwm::Config PWM_CONFIG{ PwmCount{ 1023 } };
template<typename Value> void requireError(const std::expected<Value, ConversionError> &result, ConversionError error)
{
    REQUIRE_FALSE(result);
    REQUIRE(result.error() == error);
}

static_assert(QuantityRep<float>);
static_assert(QuantityRep<double>);
static_assert(!QuantityRep<bool>);
static_assert(!QuantityRep<const bool>);
static_assert(!QuantityRep<void *>);
static_assert(Addable<AdcCount, AdcCount>);
static_assert(!Addable<AdcCount, Millivolt>);
static_assert(Subtractable<AdcCount, AdcCount>);
static_assert(!Subtractable<AdcCount, Millivolt>);
static_assert(Multipliable<AdcCount, int>);
static_assert(Multipliable<double, AdcCount>);
static_assert(!Multipliable<AdcCount, Millivolt>);
static_assert(!Multipliable<AdcCount, bool>);
static_assert(Dividable<Volt, double>);
static_assert(!Dividable<Volt, Volt>);
static_assert(!Dividable<int, Volt>);
static_assert(BitwiseCombinable<Tick, Tick>);
static_assert(!BitwiseCombinable<AdcCount, Millivolt>);
static_assert(!BitwiseCombinable<Volt, Volt>);
static_assert(BitwiseComplementable<Tick>);
static_assert(!BitwiseComplementable<Volt>);
static_assert(Shiftable<Tick, int>);
static_assert(!Shiftable<Tick, double>);
static_assert(!Shiftable<Volt, int>);
static_assert(Comparable<AdcCount, AdcCount>);
static_assert(!Comparable<AdcCount, Millivolt>);
static_assert(!std::is_convertible_v<AdcCount, Millivolt>);
static_assert(!std::is_convertible_v<std::uint32_t, AdcCount>);
static_assert(Tick{ 2 } + Tick{ 3 } == Tick{ 5 });
static_assert(AdcCount{ 1 } + AdcCount{ 2 } == AdcCount{ 3 });
static_assert(AdcCount{ std::numeric_limits<std::uint32_t>::max() } + AdcCount{ 1 } == AdcCount{ 0 });
static_assert(Temperature{ -10 } + Temperature{ 3 } == Temperature{ -7 });
static_assert(Volt{ 1.25 } + Volt{ 0.5 } == Volt{ 1.75 });
static_assert(Temperature{ -10 } - Temperature{ 3 } == Temperature{ -13 });
static_assert(AdcCount{ 0 } - AdcCount{ 1 } == AdcCount{ std::numeric_limits<std::uint32_t>::max() });
static_assert(Volt{ 1.25 } * 2 == Volt{ 2.5 });
static_assert(2 * Volt{ 1.25 } == Volt{ 2.5 });
static_assert(Volt{ 2.5 } / 2 == Volt{ 1.25 });
static_assert(Temperature{ -7 } / 2 == Temperature{ -3 });
static_assert(Tick{ 3 } * 0.5 == Quantity<TickTag, double>{ 1.5 });
static_assert(Temperature{ 3 } * 0.5F == Quantity<TemperatureTag, float>{ 1.5F });
static_assert(AdcCount{ 2 } * -1 == AdcCount{ std::numeric_limits<std::uint32_t>::max() - 1 });
static_assert(std::is_same_v<decltype(Tick{ 3 } * 2), Quantity<TickTag, decltype(std::uint16_t{} * 2)>>);
static_assert((Tick{ 0x0f } & Tick{ 0x33 }) == Tick{ 0x03 });
static_assert((Tick{ 0x0f } | Tick{ 0x33 }) == Tick{ 0x3f });
static_assert((Tick{ 0x0f } ^ Tick{ 0x33 }) == Tick{ 0x3c });
static_assert(~Tick{ 0 } == Tick{ std::numeric_limits<std::uint16_t>::max() });
static_assert((Tick{ 1 } << 4) == Tick{ 16 });
static_assert((Tick{ 16 } >> 4) == Tick{ 1 });
static_assert(std::is_same_v<decltype(Volt{ 1.0 } <=> Volt{ 2.0 }), std::partial_ordering>);
static_assert(AdcConverter<decltype(FORWARD), decltype(REVERSE)>);
static_assert(!AdcConverter<decltype(REVERSE), decltype(FORWARD)>);
static_assert(!AdcConverter<decltype([](AdcCount) { return Millivolt{ 0 }; }), decltype(REVERSE)>);
static_assert(CanConvertForward<AdcCount, decltype(ADC_CONVERTER)>);
static_assert(!CanConvertForward<Millivolt, decltype(ADC_CONVERTER)>);
static_assert(CanConvertReverse<Millivolt, decltype(ADC_CONVERTER)>);
static_assert(!CanConvertReverse<AdcCount, decltype(ADC_CONVERTER)>);
static_assert(CanConvertForward<Millivolt, decltype(SENSOR_CONVERTER)>);
static_assert(!CanConvertForward<AdcCount, decltype(SENSOR_CONVERTER)>);
static_assert(CanConvertRegistered<Millivolt, myproject::units::ToAdc, decltype(ADC_CONFIG)>);
static_assert(CanConvertRegistered<Millivolt, myproject::units::ToVolts>);
static_assert(!CanConvertRegistered<Millivolt, myproject::units::ToAdc>);
static_assert(!CanConvertRegistered<Millivolt, myproject::units::ToAdc, decltype(TIMER_CONFIG)>);
static_assert(!CanConvertRegistered<AdcCount, myproject::units::ToVolts>);
static_assert(!CanConvertRegistered<Millivolt, MissingSensor>);
static_assert(!CanConvertRegistered<Millivolt, NonEmptyTag>);
static_assert(!CanConvertRegistered<Millivolt, int>);
using TemperatureForward = myproject::units::conversion::ForwardConversion<&myproject::units::temperature::makeConverter>;
using TemperatureReverse = myproject::units::conversion::ReverseConversion<&myproject::units::temperature::makeConverter>;
static_assert(CanUseConversionAdapter<TemperatureForward, Celsius>);
static_assert(!CanUseConversionAdapter<TemperatureForward, Fahrenheit>);
static_assert(CanUseConversionAdapter<TemperatureReverse, Fahrenheit>);
static_assert(!CanUseConversionAdapter<TemperatureReverse, Celsius>);
static_assert(TemperatureForward::convert(Celsius{ 0 }) == Fahrenheit{ 32 });
static_assert(TemperatureReverse::convert(Fahrenheit{ 32 }) == Celsius{ 0 });
constexpr auto TIMER_FACTORY = [](std::uint32_t frequency, std::uint32_t multiplier) { return myproject::units::timer::makeConverter(frequency * multiplier); };
using TimerForward = myproject::units::conversion::ForwardConversion<TIMER_FACTORY>;
using TimerReverse = myproject::units::conversion::ReverseConversion<TIMER_FACTORY>;
static_assert(CanUseConversionAdapter<TimerForward, TimerTick, std::uint32_t, std::uint32_t>);
static_assert(!CanUseConversionAdapter<TimerForward, TimerTick, std::uint32_t>);
static_assert(!CanUseConversionAdapter<TimerReverse, TimerTick, std::uint32_t, std::uint32_t>);
static_assert(TimerForward::convert(TimerTick{ 42 }, 1'000'000U, 2U) == Microsecond{ 21 });
static_assert(TimerReverse::convert(Microsecond{ 21 }, 1'000'000U, 2U) == TimerTick{ 42 });
// NOLINTNEXTLINE(cppcoreguidelines-rvalue-reference-param-not-moved): Tests rvalue forwarding.
constexpr auto RVALUE_TIMER_FACTORY = [](std::uint32_t &&frequency) { return myproject::units::timer::makeConverter(frequency); };
using RvalueTimerForward = myproject::units::conversion::ForwardConversion<RVALUE_TIMER_FACTORY>;
static_assert(CanUseConversionAdapter<RvalueTimerForward, TimerTick, std::uint32_t>);
static_assert(!CanUseConversionAdapter<RvalueTimerForward, TimerTick, std::uint32_t &>);
static_assert(RvalueTimerForward::convert(TimerTick{ 42 }, 2'000'000U) == Microsecond{ 21 });
constexpr auto DIRECT_DURATION =
  [](Millisecond value,
    std::uint32_t &&factor) noexcept -> std::expected<Microsecond, ConversionError> {// NOLINT(cppcoreguidelines-rvalue-reference-param-not-moved): Tests rvalue forwarding.
    return Microsecond{ value.value() * factor };
};
using DirectDuration = myproject::units::conversion::DirectConversion<DIRECT_DURATION>;
static_assert(CanUseConversionAdapter<DirectDuration, Millisecond, std::uint32_t>);
static_assert(!CanUseConversionAdapter<DirectDuration, Millisecond, std::uint32_t &>);
static_assert(!CanUseConversionAdapter<DirectDuration, Microsecond, std::uint32_t>);
static_assert(DirectDuration::convert(Millisecond{ 2 }, 1000U) == Microsecond{ 2000 });
static_assert(noexcept(myproject::units::conversion::QuantityConversion<Millivolt, myproject::units::ToVolts>::convert(Millivolt{ 0 })));
static_assert(Millivolt{ 1650 }.conv(myproject::units::ToAdc{}, ADC_CONFIG) == AdcCount{ 2047 });
static_assert(Millivolt{ 1650 }.conv(myproject::units::ToVolts{}) == myproject::units::Volt{ 1.65 });
static_assert(AdcCount{ 4095 }.conv(myproject::units::ToMillivolts{}, ADC_CONFIG) == Millivolt{ 3300 });
static_assert(Millivolt{ 1600 }.conv(myproject::units::ToMilliamps{}, SENSOR_CONFIG) == Milliampere{ -100 });
static_assert(Milliampere{ -100 }.conv(myproject::units::ToMillivolts{}, SENSOR_CONFIG) == Millivolt{ 1600 });
static_assert(TimerTick{ 42 }.conv(myproject::units::ToMicroseconds{}, TIMER_CONFIG) == Microsecond{ 21 });
static_assert(Microsecond{ 21 }.conv(myproject::units::ToTicks{}, TIMER_CONFIG) == TimerTick{ 42 });
static_assert(PwmCount{ 1023 }.conv(myproject::units::ToDutyCycle{}, PWM_CONFIG) == DutyCycle{ 10000 });
static_assert(DutyCycle{ 10000 }.conv(myproject::units::ToPwmCounts{}, PWM_CONFIG) == PwmCount{ 1023 });
static_assert(Celsius{ 0 }.conv(myproject::units::ToFahrenheit{}) == Fahrenheit{ 32 });
static_assert(Fahrenheit{ 32 }.conv(myproject::units::ToCelsius{}) == Celsius{ 0 });
static_assert(Millisecond{ 2 }.conv(myproject::units::ToMicroseconds{}) == Microsecond{ 2000 });
static_assert(Microsecond{ 2000 }.conv(myproject::units::ToMilliseconds{}) == Millisecond{ 2 });
static_assert(std::same_as<units::adc::Count, Quantity<units::AdcCountTag>>);
static_assert(std::same_as<units::voltage::Volt, Quantity<units::VoltTag, double>>);
static_assert(std::same_as<units::current::Milliampere, Quantity<units::MilliampereTag, std::int32_t>>);
static_assert(std::same_as<units::temperature::Fahrenheit, Quantity<units::FahrenheitTag, double>>);
static_assert(std::same_as<units::AdcCountTag, units::adc::AdcCountTag>);
static_assert(std::same_as<units::MillivoltTag, units::voltage::MillivoltTag>);
static_assert(std::same_as<units::VoltTag, units::voltage::VoltTag>);
static_assert(std::same_as<units::TimerTickTag, units::time::TimerTickTag>);
static_assert(std::same_as<units::MillisecondTag, units::time::MillisecondTag>);
static_assert(std::same_as<units::MicrosecondTag, units::time::MicrosecondTag>);
static_assert(std::same_as<units::PwmCountTag, units::pwm::PwmCountTag>);
static_assert(std::same_as<units::DutyCycleTag, units::pwm::DutyCycleTag>);
static_assert(std::same_as<units::MilliampereTag, units::current::MilliampereTag>);
static_assert(std::same_as<units::CelsiusTag, units::temperature::CelsiusTag>);
static_assert(std::same_as<units::FahrenheitTag, units::temperature::FahrenheitTag>);
static_assert(units::adc::Count{ 4095 }.conv(units::ToMillivolts{}, ADC_CONFIG) == units::voltage::Millivolt{ 3300 });
static_assert(units::voltage::Millivolt{ 1650 }.conv(units::ToVolts{}) == units::voltage::Volt{ 1.65 });
static_assert(units::time::TimerTick{ 42 }.conv(units::ToMicroseconds{}, TIMER_CONFIG) == units::time::Microsecond{ 21 });
static_assert(units::time::Microsecond{ 2000 }.conv(units::ToMilliseconds{}) == units::time::Millisecond{ 2 });
static_assert(units::pwm::Count{ 1023 }.conv(units::ToDutyCycle{}, PWM_CONFIG) == units::pwm::DutyCycle{ 10000 });
static_assert(units::voltage::Millivolt{ 1600 }.conv(units::ToMilliamps{}, SENSOR_CONFIG) == units::current::Milliampere{ -100 });
static_assert(units::temperature::Celsius{ 0 }.conv(units::ToFahrenheit{}) == units::temperature::Fahrenheit{ 32 });
static_assert(registry_test::Distance{ 42 }.conv(registry_test::ToValue{}) == std::uint32_t{ 42 });
static_assert(AdcCount{ 2048 }.convertForward(ADC_CONVERTER) == Millivolt{ 1650 });
static_assert(Millivolt{ 1650 }.convertReverse(ADC_CONVERTER) == AdcCount{ 2047 });
static_assert(Millivolt{ 1600 }.convertForward(SENSOR_CONVERTER) == Milliampere{ -100 });
static_assert(AdcCount{ 2048 }.convertForward(ADC_CONVERTER).and_then([](Millivolt voltage) { return voltage.convertForward(SENSOR_CONVERTER); }) == Milliampere{ 0 });
static_assert(ADC_CONVERTER.to(AdcCount{ 2048 }) == Millivolt{ 1650 });
static_assert(ADC_CONVERTER.from(Millivolt{ 1650 }) == AdcCount{ 2047 });
static_assert(ADC_CONVERTER.to(AdcCount{ 4095 }) == Millivolt{ 3300 });
static_assert(ADC_CONVERTER.from(Millivolt{ 3300 }) == AdcCount{ 4095 });
static_assert(myproject::units::timer::makeConverter(2'000'000).to(TimerTick{ 42 }) == Microsecond{ 21 });
static_assert(myproject::units::pwm::makeConverter(PwmCount{ 100 }).to(PwmCount{ 25 }) == DutyCycle{ 2500 });
static_assert(myproject::units::sensor::makeConverter(Millivolt{ 1650 }, 2, 1).to(Millivolt{ 1600 }) == Milliampere{ -100 });
static_assert(myproject::units::temperature::makeConverter().to(Celsius{ 0.0 }) == Fahrenheit{ 32.0 });
static_assert(myproject::units::duration::makeConverter().to(Millisecond{ 2 }) == Microsecond{ 2000 });
static_assert(!myproject::units::temperature::makeConverter().to(Celsius{ std::numeric_limits<double>::max() }));
static_assert(myproject::units::temperature::makeConverter().to(Celsius{ std::numeric_limits<double>::max() / 1.8 }));
}// namespace

TEST_CASE("Floating point quantities retain floating point comparison semantics", "[units]")
{
    const Volt nan{ std::numeric_limits<double>::quiet_NaN() };
    REQUIRE((nan <=> Volt{ 1.0 }) == std::partial_ordering::unordered);
    REQUIRE_FALSE(nan == nan);
}

TEST_CASE("Configured converters preserve conversion errors", "[units]")
{
    const auto excessiveCount = ADC_CONVERTER.to(AdcCount{ 4096 });
    REQUIRE_FALSE(excessiveCount);
    REQUIRE(excessiveCount.error() == ConversionError::outOfRange);

    const auto excessiveVoltage = ADC_CONVERTER.from(Millivolt{ 3301 });
    REQUIRE_FALSE(excessiveVoltage);
    REQUIRE(excessiveVoltage.error() == ConversionError::outOfRange);
}

TEST_CASE("Quantities select converters and preserve errors", "[units]")
{
    const auto voltage = AdcCount{ 2048 }.convertForward(ADC_CONVERTER);
    REQUIRE(voltage == Millivolt{ 1650 });
    REQUIRE(voltage->convertReverse(ADC_CONVERTER) == AdcCount{ 2047 });
    REQUIRE(voltage->convertForward(SENSOR_CONVERTER) == Milliampere{ 0 });

    const auto invalid = AdcCount{ 4096 }.convertForward(ADC_CONVERTER);
    requireError(invalid, ConversionError::outOfRange);
    const auto chained = invalid.and_then([](Millivolt value) { return value.convertForward(SENSOR_CONVERTER); });
    requireError(chained, ConversionError::outOfRange);

    constexpr auto INVALID_SENSOR = myproject::units::sensor::makeConverter(Millivolt{ 1650 }, 0, 1);
    const auto invalidSensor = voltage.and_then([&](Millivolt value) { return value.convertForward(INVALID_SENSOR); });
    requireError(invalidSensor, ConversionError::invalidSensorGain);
}

TEST_CASE("Registered quantity conversions preserve errors and configuration", "[units]")
{
    requireError(Millivolt{ 3301 }.conv(myproject::units::ToAdc{}, ADC_CONFIG), ConversionError::outOfRange);
    requireError(Millivolt{ 0 }.conv(myproject::units::ToAdc{}, myproject::units::adc::Config{ .maximum = AdcCount{ 0 }, .reference = Millivolt{ 3300 } }),
      ConversionError::invalidAdcMaximum);
    requireError(TimerTick{ 1 }.conv(myproject::units::ToMicroseconds{}, myproject::units::timer::Config{ 0 }), ConversionError::invalidTimerFrequency);
    requireError(PwmCount{ 0 }.conv(myproject::units::ToDutyCycle{}, myproject::units::pwm::Config{ PwmCount{ 0 } }), ConversionError::invalidPwmMaximum);
    requireError(Millivolt{ 1650 }.conv(myproject::units::ToMilliamps{}, myproject::units::sensor::Config{ .offset = Millivolt{ 1650 }, .numerator = 0, .denominator = 1 }),
      ConversionError::invalidSensorGain);
    requireError(Millisecond{ 4294968 }.conv(myproject::units::ToMicroseconds{}), ConversionError::outOfRange);
    requireError(Celsius{ std::numeric_limits<double>::infinity() }.conv(myproject::units::ToFahrenheit{}), ConversionError::nonFinite);
    REQUIRE(Millivolt{ 1650 }.conv(myproject::units::ToAdc{}, myproject::units::adc::Config{ .maximum = AdcCount{ 1023 }, .reference = Millivolt{ 3300 } }) == AdcCount{ 511 });
    constexpr Millivolt READING{ 1650 };
    REQUIRE(READING.conv(myproject::units::ToMilliamps{}, SENSOR_CONFIG) == Milliampere{ 0 });
    REQUIRE(READING.conv(myproject::units::ToMilliamps{}, myproject::units::sensor::Config{ .offset = Millivolt{ 1600 }, .numerator = 1, .denominator = 1 }) == Milliampere{ 50 });
    requireError(Fahrenheit{ std::numeric_limits<double>::infinity() }.conv(myproject::units::ToCelsius{}), ConversionError::nonFinite);
}

// NOLINTNEXTLINE(readability-function-cognitive-complexity): Catch2 assertions expand into control flow.
TEST_CASE("Converters support floating point quantities and domain errors", "[units]")
{
    enum class VoltageError : std::uint8_t { Negative };
    const auto forward = [](Volt value) -> std::expected<ScaledVolt, VoltageError> {
        if (value.value() < 0.0) { return std::unexpected{ VoltageError::Negative }; }
        return ScaledVolt{ value.value() * 2.0 };
    };
    const auto reverse = [](ScaledVolt value) -> std::expected<Volt, VoltageError> {
        if (value.value() < 0.0) { return std::unexpected{ VoltageError::Negative }; }
        return Volt{ value.value() / 2.0 };
    };
    const Converter<Volt, ScaledVolt, decltype(forward), decltype(reverse), VoltageError> converter{ forward, reverse };

    REQUIRE(converter.to(Volt{ 1.25 }) == ScaledVolt{ 2.5 });
    REQUIRE(converter.from(ScaledVolt{ 2.5 }) == Volt{ 1.25 });
    REQUIRE(Volt{ 1.25 }.convertForward(converter) == ScaledVolt{ 2.5 });
    REQUIRE(ScaledVolt{ 2.5 }.convertReverse(converter) == Volt{ 1.25 });
    const auto invalid = converter.to(Volt{ -1.0 });
    REQUIRE_FALSE(invalid);
    REQUIRE(invalid.error() == VoltageError::Negative);
    const auto invalidQuantity = Volt{ -1.0 }.convertForward(converter);
    REQUIRE_FALSE(invalidQuantity);
    REQUIRE(invalidQuantity.error() == VoltageError::Negative);
    const auto invalidReverse = converter.from(ScaledVolt{ -1.0 });
    REQUIRE_FALSE(invalidReverse);
    REQUIRE(invalidReverse.error() == VoltageError::Negative);
}

TEST_CASE("ADC and voltage conversions use the configured scale", "[units]")
{
    constexpr AdcCount MAXIMUM{ 4095 };
    constexpr Millivolt REFERENCE{ 3300 };
    constexpr auto CONVERTER = makeConverter(MAXIMUM, REFERENCE);
    constexpr auto ZERO_REFERENCE = makeConverter(MAXIMUM, Millivolt{ 0 });

    REQUIRE(CONVERTER.to(AdcCount{ 0 }) == Millivolt{ 0 });
    REQUIRE(CONVERTER.to(AdcCount{ 2048 }) == Millivolt{ 1650 });
    REQUIRE(CONVERTER.to(MAXIMUM) == REFERENCE);
    REQUIRE(CONVERTER.from(Millivolt{ 0 }) == AdcCount{ 0 });
    REQUIRE(CONVERTER.from(Millivolt{ 1650 }) == AdcCount{ 2047 });
    REQUIRE(CONVERTER.from(REFERENCE) == MAXIMUM);
    REQUIRE(ZERO_REFERENCE.to(MAXIMUM) == Millivolt{ 0 });
}

TEST_CASE("ADC conversions reject invalid input", "[units]")
{
    constexpr auto ZERO_MAXIMUM = makeConverter(AdcCount{ 0 }, Millivolt{ 3300 });
    constexpr auto ZERO_REFERENCE = makeConverter(AdcCount{ 4095 }, Millivolt{ 0 });
    const auto zeroMaximumForward = ZERO_MAXIMUM.to(AdcCount{ 0 });
    REQUIRE_FALSE(zeroMaximumForward);
    REQUIRE(zeroMaximumForward.error() == ConversionError::invalidAdcMaximum);

    const auto excessiveCount = ADC_CONVERTER.to(AdcCount{ 4096 });
    REQUIRE_FALSE(excessiveCount);
    REQUIRE(excessiveCount.error() == ConversionError::outOfRange);

    const auto zeroMaximumReverse = ZERO_MAXIMUM.from(Millivolt{ 0 });
    REQUIRE_FALSE(zeroMaximumReverse);
    REQUIRE(zeroMaximumReverse.error() == ConversionError::invalidAdcMaximum);

    const auto zeroReference = ZERO_REFERENCE.from(Millivolt{ 0 });
    REQUIRE_FALSE(zeroReference);
    REQUIRE(zeroReference.error() == ConversionError::invalidReferenceVoltage);

    const auto excessiveVoltage = ADC_CONVERTER.from(Millivolt{ 3301 });
    REQUIRE_FALSE(excessiveVoltage);
    REQUIRE(excessiveVoltage.error() == ConversionError::outOfRange);
}

TEST_CASE("ADC conversions handle the largest 32-bit inputs", "[units]")
{
    constexpr auto MAX = std::numeric_limits<std::uint32_t>::max();
    constexpr auto CONVERTER = makeConverter(AdcCount{ MAX }, Millivolt{ MAX });
    REQUIRE(CONVERTER.to(AdcCount{ MAX }) == Millivolt{ MAX });
    REQUIRE(CONVERTER.from(Millivolt{ MAX }) == AdcCount{ MAX });
}

TEST_CASE("ADC converters retain their configuration by value", "[units]")
{
    AdcCount maximum{ 1023 };
    Millivolt reference{ 5000 };
    const auto converter = makeConverter(maximum, reference);
    maximum = AdcCount{ 4095 };
    reference = Millivolt{ 3300 };

    REQUIRE(converter.to(AdcCount{ 1023 }) == Millivolt{ 5000 });
    REQUIRE(converter.from(Millivolt{ 5000 }) == AdcCount{ 1023 });
    const auto excessiveCount = converter.to(maximum);
    REQUIRE_FALSE(excessiveCount);
    REQUIRE(excessiveCount.error() == ConversionError::outOfRange);
    REQUIRE(converter.from(reference) == AdcCount{ 675 });
}

TEST_CASE("Timer conversions use frequency and check limits", "[units]")
{
    constexpr auto CONVERTER = myproject::units::timer::makeConverter(2'000'000);
    REQUIRE(CONVERTER.to(TimerTick{ 43 }) == Microsecond{ 21 });
    REQUIRE(CONVERTER.from(Microsecond{ 21 }) == TimerTick{ 42 });
    REQUIRE(CONVERTER.to(TimerTick{ 0 }) == Microsecond{ 0 });

    constexpr auto ZERO = myproject::units::timer::makeConverter(0);
    requireError(ZERO.to(TimerTick{ 0 }), ConversionError::invalidTimerFrequency);
    requireError(ZERO.from(Microsecond{ 0 }), ConversionError::invalidTimerFrequency);
    constexpr auto MAX = std::numeric_limits<std::uint32_t>::max();
    requireError(myproject::units::timer::makeConverter(1).to(TimerTick{ MAX }), ConversionError::outOfRange);
    requireError(myproject::units::timer::makeConverter(MAX).from(Microsecond{ MAX }), ConversionError::outOfRange);
    REQUIRE(myproject::units::timer::makeConverter(1'000'000).to(TimerTick{ MAX }) == Microsecond{ MAX });
}

TEST_CASE("PWM conversions use basis points and validate range", "[units]")
{
    constexpr auto CONVERTER = myproject::units::pwm::makeConverter(PwmCount{ 1023 });
    REQUIRE(CONVERTER.to(PwmCount{ 0 }) == DutyCycle{ 0 });
    REQUIRE(CONVERTER.to(PwmCount{ 512 }) == DutyCycle{ 5004 });
    REQUIRE(CONVERTER.to(PwmCount{ 1023 }) == DutyCycle{ 10'000 });
    REQUIRE(CONVERTER.from(DutyCycle{ 5000 }) == PwmCount{ 511 });
    REQUIRE(CONVERTER.from(DutyCycle{ 10'000 }) == PwmCount{ 1023 });
    requireError(CONVERTER.to(PwmCount{ 1024 }), ConversionError::outOfRange);
    requireError(CONVERTER.from(DutyCycle{ 10'001 }), ConversionError::outOfRange);

    constexpr auto ZERO = myproject::units::pwm::makeConverter(PwmCount{ 0 });
    requireError(ZERO.to(PwmCount{ 0 }), ConversionError::invalidPwmMaximum);
    requireError(ZERO.from(DutyCycle{ 0 }), ConversionError::invalidPwmMaximum);
    constexpr auto MAX = std::numeric_limits<std::uint32_t>::max();
    constexpr auto LARGEST = myproject::units::pwm::makeConverter(PwmCount{ MAX });
    REQUIRE(LARGEST.to(PwmCount{ MAX }) == DutyCycle{ 10'000 });
    REQUIRE(LARGEST.from(DutyCycle{ 10'000 }) == PwmCount{ MAX });
}

TEST_CASE("Sensor conversions use signed current and rational calibration", "[units]")
{
    constexpr auto CONVERTER = myproject::units::sensor::makeConverter(Millivolt{ 1650 }, 2, 3);
    REQUIRE(CONVERTER.to(Millivolt{ 1650 }) == Milliampere{ 0 });
    REQUIRE(CONVERTER.to(Millivolt{ 1700 }) == Milliampere{ 33 });
    REQUIRE(CONVERTER.to(Millivolt{ 1600 }) == Milliampere{ -33 });
    REQUIRE(CONVERTER.from(Milliampere{ 34 }) == Millivolt{ 1701 });
    REQUIRE(CONVERTER.from(Milliampere{ -34 }) == Millivolt{ 1599 });
    REQUIRE(myproject::units::sensor::makeConverter(Millivolt{ 1650 }, 2, 1).from(Milliampere{ -1 }) == Millivolt{ 1650 });
    requireError(CONVERTER.from(Milliampere{ -1101 }), ConversionError::outOfRange);

    constexpr auto ZERO_NUMERATOR = myproject::units::sensor::makeConverter(Millivolt{ 0 }, 0, 1);
    constexpr auto ZERO_DENOMINATOR = myproject::units::sensor::makeConverter(Millivolt{ 0 }, 1, 0);
    requireError(ZERO_NUMERATOR.to(Millivolt{ 0 }), ConversionError::invalidSensorGain);
    requireError(ZERO_NUMERATOR.from(Milliampere{ 0 }), ConversionError::invalidSensorGain);
    requireError(ZERO_DENOMINATOR.to(Millivolt{ 0 }), ConversionError::invalidSensorGain);
    requireError(ZERO_DENOMINATOR.from(Milliampere{ 0 }), ConversionError::invalidSensorGain);

    constexpr auto MAX = std::numeric_limits<std::uint32_t>::max();
    constexpr auto EXTREME = myproject::units::sensor::makeConverter(Millivolt{ 0 }, MAX, 1);
    requireError(EXTREME.to(Millivolt{ MAX }), ConversionError::outOfRange);
    requireError(myproject::units::sensor::makeConverter(Millivolt{ MAX }, 1, 1).from(Milliampere{ 1 }), ConversionError::outOfRange);

    constexpr auto MIN_CURRENT = std::numeric_limits<std::int32_t>::min();
    constexpr auto NEGATIVE_LIMIT = myproject::units::sensor::makeConverter(Millivolt{ 2'147'483'648U }, 1, 1);
    REQUIRE(NEGATIVE_LIMIT.to(Millivolt{ 0 }) == Milliampere{ MIN_CURRENT });
    REQUIRE(NEGATIVE_LIMIT.from(Milliampere{ MIN_CURRENT }) == Millivolt{ 0 });
}

TEST_CASE("Temperature conversions reject non-finite and out-of-range values", "[units]")
{
    constexpr auto CONVERTER = myproject::units::temperature::makeConverter();
    REQUIRE(CONVERTER.to(Celsius{ -40.0 }) == Fahrenheit{ -40.0 });
    REQUIRE(CONVERTER.to(Celsius{ -300.0 }) == Fahrenheit{ -508.0 });
    REQUIRE(CONVERTER.to(Celsius{ 100.0 }) == Fahrenheit{ 212.0 });
    const auto freezing = CONVERTER.from(Fahrenheit{ 32.0 });
    REQUIRE(freezing);
    REQUIRE(freezing->value() == Catch::Approx(0.0));
    const auto boiling = CONVERTER.from(Fahrenheit{ 212.0 });
    REQUIRE(boiling);
    REQUIRE(boiling->value() == Catch::Approx(100.0));

    constexpr auto NAN_VALUE = std::numeric_limits<double>::quiet_NaN();
    constexpr auto INFINITY_VALUE = std::numeric_limits<double>::infinity();
    constexpr auto MAX = std::numeric_limits<double>::max();
    requireError(CONVERTER.to(Celsius{ NAN_VALUE }), ConversionError::nonFinite);
    requireError(CONVERTER.from(Fahrenheit{ NAN_VALUE }), ConversionError::nonFinite);
    requireError(CONVERTER.to(Celsius{ INFINITY_VALUE }), ConversionError::nonFinite);
    requireError(CONVERTER.from(Fahrenheit{ -INFINITY_VALUE }), ConversionError::nonFinite);
    requireError(CONVERTER.to(Celsius{ MAX }), ConversionError::outOfRange);
    requireError(CONVERTER.to(Celsius{ -MAX }), ConversionError::outOfRange);
    REQUIRE(CONVERTER.from(Fahrenheit{ MAX }));
    REQUIRE(CONVERTER.from(Fahrenheit{ -MAX }));
}

TEST_CASE("Duration conversions check overflow and truncate fractions", "[units]")
{
    constexpr auto CONVERTER = myproject::units::duration::makeConverter();
    REQUIRE(CONVERTER.to(Millisecond{ 4294967 }) == Microsecond{ 4'294'967'000U });
    requireError(CONVERTER.to(Millisecond{ 4294968 }), ConversionError::outOfRange);
    REQUIRE(CONVERTER.from(Microsecond{ 1499 }) == Millisecond{ 1 });
    REQUIRE(CONVERTER.from(Microsecond{ 999 }) == Millisecond{ 0 });
}
