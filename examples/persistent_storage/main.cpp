#include <cstdint>
#include <myproject/persistent_storage.hpp>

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

using LayoutV1 = storage::VersionedLayout<ConfigV1, 1, 4>;
using LayoutV2 = storage::VersionedLayout<ConfigV2, 2, 8>;

constexpr ConfigV2 migrate(ConfigV1 config) { return { .baud = config.baud, .timeoutMs = 100 }; }

static_assert(LayoutV1::VERSION == 1 && LayoutV2::VERSION == 2);
static_assert(storage::Migratable<LayoutV1::Data, LayoutV2::Data>);
constexpr auto CONFIG = storage::migrateRecord<LayoutV2::Data>(ConfigV1{ 115200 });
static_assert(CONFIG.baud == 115200 && CONFIG.timeoutMs == 100);
}// namespace

int main() { return CONFIG.baud == 115200 && CONFIG.timeoutMs == 100 ? 0 : 1; }
