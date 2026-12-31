#pragma once

#include <array>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <span>

namespace myproject::hardware {

template<typename Pin>
concept OutputPin = requires(Pin &pin, bool level) {
    { pin.set(level) } -> std::same_as<void>;
};

template<typename Pin>
concept InputPin = requires(const Pin &pin) {
    { pin.read() } -> std::convertible_to<bool>;
};

template<typename Bus>
concept SpiBus = requires(Bus &bus, std::span<const std::uint8_t> tx, std::span<std::uint8_t> rx) {
    { bus.transfer(tx, rx) } -> std::same_as<void>;
};

template<typename Bus>
concept I2cBus = requires(Bus &bus, std::uint16_t address, std::span<const std::uint8_t> tx, std::span<std::uint8_t> rx) {
    { bus.write(address, tx) } -> std::same_as<void>;
    { bus.read(address, rx) } -> std::same_as<void>;
};

template<typename Buffer, typename Value>
concept DmaBuffer = requires(Buffer &buffer) {
    { buffer.data() } -> std::convertible_to<Value *>;
    { buffer.size() } -> std::convertible_to<std::size_t>;
};

class MockOutputPin
{
  public:
    void set(bool level) noexcept { m_level = level; }
    [[nodiscard]] bool level() const noexcept { return m_level; }

  private:
    bool m_level{};
};

class MockInputPin
{
  public:
    explicit MockInputPin(bool level) noexcept : m_level(level) {}
    [[nodiscard]] bool read() const noexcept { return m_level; }

  private:
    bool m_level{};
};

class MockSpiBus
{
  public:
    void transfer(std::span<const std::uint8_t> tx, std::span<std::uint8_t> rx) noexcept
    {
        const auto count = tx.size() < rx.size() ? tx.size() : rx.size();
        for (std::size_t i = 0; i < count; ++i) { rx[i] = tx[i]; }
        m_transferred = count;
    }

    [[nodiscard]] std::size_t transferred() const noexcept { return m_transferred; }

  private:
    std::size_t m_transferred{};
};

class MockI2cBus
{
  public:
    void write(std::uint16_t address, std::span<const std::uint8_t> tx) noexcept
    {
        m_address = address;
        m_written = tx.size();
    }

    void read(std::uint16_t address, std::span<std::uint8_t> rx) noexcept
    {
        m_address = address;
        for (std::size_t i = 0; i < rx.size(); ++i) { rx[i] = 0; }
        m_read = rx.size();
    }

    [[nodiscard]] std::uint16_t address() const noexcept { return m_address; }
    [[nodiscard]] std::size_t written() const noexcept { return m_written; }
    [[nodiscard]] std::size_t read() const noexcept { return m_read; }

  private:
    std::uint16_t m_address{};
    std::size_t m_written{};
    std::size_t m_read{};
};

template<std::size_t Size> class MockDmaBuffer
{
  public:
    [[nodiscard]] std::uint8_t *data() noexcept { return m_data.data(); }
    [[nodiscard]] const std::uint8_t *data() const noexcept { return m_data.data(); }
    [[nodiscard]] constexpr std::size_t size() const noexcept { return m_data.size(); }
    [[nodiscard]] std::uint8_t &operator[](std::size_t index) noexcept { return m_data[index]; }

  private:
    std::array<std::uint8_t, Size> m_data{};
};

static_assert(OutputPin<MockOutputPin>);
static_assert(InputPin<MockInputPin>);
static_assert(SpiBus<MockSpiBus>);
static_assert(I2cBus<MockI2cBus>);
static_assert(DmaBuffer<MockDmaBuffer<16>, std::uint8_t>);

}// namespace myproject::hardware
