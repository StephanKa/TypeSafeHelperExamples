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
constexpr ConfigV2 migrate(ConfigV1 config) { return { config.m_baud, 100 }; }

using LayoutV1 = storage::VersionedLayout<ConfigV1, 1, 4>;
using LayoutV2 = storage::VersionedLayout<ConfigV2, 2, 8>;
static_assert(LayoutV1::SIZE == 4 && LayoutV2::SIZE == 8);
static_assert(storage::Migratable<LayoutV1::Data, LayoutV2::Data>);
static_assert(storage::migrateRecord<LayoutV2::Data>(ConfigV1{ 9600 }).m_timeoutMs == 100);
}// namespace

int main() { return 0; }
