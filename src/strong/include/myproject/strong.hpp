#pragma once

#include <concepts>
#include <utility>

namespace myproject::strong {

template<typename T, typename Tag> class Strong
{
  public:
    template<std::same_as<T> U> explicit constexpr Strong(U value) : m_value(std::move(value)) {}

    [[nodiscard]] constexpr const T &get() const noexcept { return m_value; }

    [[nodiscard]] constexpr T &get() noexcept { return m_value; }

    [[nodiscard]] constexpr const T *operator->() const noexcept
        requires(!std::is_scalar_v<T>)
    { return &m_value; }

    constexpr bool operator==(const Strong &) const = default;

  private:
    T m_value;
};

template<typename T, typename Tag> [[nodiscard]] constexpr Strong<T, Tag> makeStrong(T value) { return Strong<T, Tag>{ value }; }

}// namespace myproject::strong
