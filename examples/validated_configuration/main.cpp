#include <iostream>
#include <myproject/validated_configuration.hpp>

int main()
{
    constexpr auto CONFIG = myproject::validated_configuration::Builder<>{}.baud(115200).pin(9).build();
    std::cout << "Baud: " << CONFIG.m_baud << ", pin: " << CONFIG.m_pin << '\n';
}
