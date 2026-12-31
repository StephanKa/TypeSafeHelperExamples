#include <cstdint>
#include <myproject/persistent_storage.hpp>

namespace {
namespace storage = myproject::persistent_storage;

struct ConfigV1
{
    std::uint32_t m_baud;
};
struct ConfigV2
{
    std::uint32_t m_baud;
    std::uint32_t m_timeoutMs;
};

using LayoutV1 = storage::VersionedLayout<ConfigV1, 1, 4>;
using LayoutV2 = storage::VersionedLayout<ConfigV2, 2, 8>;

constexpr ConfigV2 migrate(ConfigV1 config) { return { config.m_baud, 100 }; }

static_assert(LayoutV1::VERSION == 1 && LayoutV2::VERSION == 2);
static_assert(storage::Migratable<LayoutV1::Data, LayoutV2::Data>);
constexpr auto CONFIG = storage::migrateRecord<LayoutV2::Data>(ConfigV1{ 115200 });
static_assert(CONFIG.m_baud == 115200 && CONFIG.m_timeoutMs == 100);
}// namespace

int main() { return CONFIG.m_baud == 115200 && CONFIG.m_timeoutMs == 100 ? 0 : 1; }
