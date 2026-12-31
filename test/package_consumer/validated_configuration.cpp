#include <myproject/validated_configuration.hpp>

constexpr auto CONFIG = myproject::validated_configuration::Builder<>{}.baud(115200).pin(9).build();
static_assert(CONFIG.m_baud == 115200 && CONFIG.m_pin == 9);

int main() { return 0; }
