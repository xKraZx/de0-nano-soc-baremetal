#pragma once

#include <hwlib.h>
#include <alt_bridge_manager.h>

#include <cstdint>

constexpr uintptr_t H2F_WINDOW_BASE = 0xC0000000u;
constexpr uintptr_t LWH2F_WINDOW_BASE = 0xFF200000u;

ALT_STATUS_CODE bridges_remap();
ALT_STATUS_CODE bridge_enable(ALT_BRIDGE_t bridge);
ALT_STATUS_CODE bridge_disable(ALT_BRIDGE_t bridge);
