#pragma once

#include <cstdint>

extern "C" uint32_t ref_loop(uint32_t iterations);

extern "C" uint32_t write_u8(volatile void *addr, uint32_t count);
extern "C" uint32_t write_u16(volatile void *addr, uint32_t count);
extern "C" uint32_t write_u32(volatile void *addr, uint32_t count);
