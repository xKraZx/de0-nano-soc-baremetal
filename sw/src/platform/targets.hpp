#pragma once

#include <hps_0.h>

#include <cstdint>
#include <optional>

#include "bridges.hpp"

struct Target
{
    const char *group;
    uintptr_t base;
    uint32_t bytes;
    uint32_t mhz;
    std::optional<ALT_BRIDGE_t> bridge;
};

constexpr Target H2F_OCM = {
    "H2F",
    H2F_WINDOW_BASE + ONCHIP_MEMORY2_0_BASE,
    ONCHIP_MEMORY2_0_SPAN,
    H2F_OCM_INFO_FREQ / 1000000u,
    ALT_BRIDGE_H2F,
};

constexpr Target LW_OCM = {
    "LW",
    LWH2F_WINDOW_BASE + ONCHIP_MEMORY2_1_BASE,
    ONCHIP_MEMORY2_1_SPAN,
    H2F_OCM_INFO_FREQ / 1000000u,
    ALT_BRIDGE_LWH2F,
};

extern const Target SDRAM_BUF;
