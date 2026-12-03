extern "C" {
#include <alt_address_space.h>
}

#include "bridges.hpp"

ALT_STATUS_CODE bridges_remap()
{
    return alt_addr_space_remap(ALT_ADDR_SPACE_MPU_ZERO_AT_OCRAM,
                                ALT_ADDR_SPACE_NONMPU_ZERO_AT_SDRAM,
                                ALT_ADDR_SPACE_H2F_ACCESSIBLE,
                                ALT_ADDR_SPACE_LWH2F_ACCESSIBLE);
}

ALT_STATUS_CODE bridge_enable(ALT_BRIDGE_t bridge)
{
    return alt_bridge_init(bridge, NULL, NULL);
}

ALT_STATUS_CODE bridge_disable(ALT_BRIDGE_t bridge)
{
    return alt_bridge_uninit(bridge, NULL, NULL);
}
