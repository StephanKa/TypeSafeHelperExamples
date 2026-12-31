#pragma once

#include <concepts>
#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace myproject::persistent_storage {

template<typename Record, std::size_t ExpectedSize>
concept RecordLayout = std::is_standard_layout_v<Record> && std::is_trivially_copyable_v<Record> && sizeof(Record) == ExpectedSize;

template<typename Record, std::uint32_t Version, std::size_t ExpectedSize>
    requires RecordLayout<Record, ExpectedSize>
struct VersionedLayout
{
    using Data = Record;
    static constexpr std::uint32_t VERSION{ Version };
    static constexpr std::size_t SIZE{ ExpectedSize };
};

template<typename Old, typename New>
concept Migratable = requires(const Old &old) {
    { migrate(old) } -> std::same_as<New>;
};

template<typename New, typename Old>
    requires Migratable<Old, New>
[[nodiscard]] constexpr New migrateRecord(const Old &old)
{ return migrate(old); }

}// namespace myproject::persistent_storage
