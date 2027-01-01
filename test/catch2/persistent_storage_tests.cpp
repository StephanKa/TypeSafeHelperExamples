#include <catch2/catch_all.hpp>
#include <cstdint>
#include <myproject/persistent_storage.hpp>
#include <type_traits>

namespace {
namespace storage = myproject::persistent_storage;

struct ConfigV1
{
    std::uint32_t baud;
};
struct ConfigV2
{
    std::uint32_t baud;
    std::uint32_t timeoutMs;
};
struct ConfigV3
{
    std::uint32_t baud;
};
struct NonTrivial// NOLINT(cppcoreguidelines-special-member-functions): Deliberately nontrivial test type.
{
    ~NonTrivial() {}// NOLINT(modernize-use-equals-default): A user-provided destructor makes this type nontrivial.
    std::uint32_t baud;
};

constexpr ConfigV2 migrate(ConfigV1 config) { return { .baud = config.baud, .timeoutMs = 100 }; }

template<typename Old, typename New>
concept MigrationCallable = requires(const Old &old) { storage::migrateRecord<New>(old); };

using LayoutV1 = storage::VersionedLayout<ConfigV1, 1, 4>;
using LayoutV2 = storage::VersionedLayout<ConfigV2, 2, 8>;
static_assert(LayoutV1::VERSION == 1 && LayoutV1::SIZE == 4);
static_assert(LayoutV2::VERSION == 2 && LayoutV2::SIZE == 8);
static_assert(std::same_as<LayoutV1::Data, ConfigV1>);
static_assert(!storage::RecordLayout<ConfigV1, 8>);
static_assert(!storage::RecordLayout<NonTrivial, sizeof(NonTrivial)>);
static_assert(storage::Migratable<ConfigV1, ConfigV2>);
static_assert(!storage::Migratable<ConfigV1, ConfigV3>);
static_assert(!storage::Migratable<ConfigV2, ConfigV1>);
static_assert(!MigrationCallable<ConfigV1, ConfigV3>);
static_assert(!MigrationCallable<ConfigV2, ConfigV1>);

constexpr auto CONFIG = storage::migrateRecord<ConfigV2>(ConfigV1{ 9600 });
static_assert(CONFIG.baud == 9600 && CONFIG.timeoutMs == 100);
}// namespace

TEST_CASE("Persistent storage migrations preserve configuration values", "[persistent_storage]")
{
    const auto config = storage::migrateRecord<ConfigV2>(ConfigV1{ 115200 });
    REQUIRE(config.baud == 115200);
    REQUIRE(config.timeoutMs == 100);
}
