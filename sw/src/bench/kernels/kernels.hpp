#pragma once

#include <cstdint>

extern "C" uint32_t ref_loop(uint32_t iterations);

extern "C" uint32_t write_u8(volatile void *addr, uint32_t count, uint32_t *result);
extern "C" uint32_t write_u16(volatile void *addr, uint32_t count, uint32_t *result);
extern "C" uint32_t write_u32(volatile void *addr, uint32_t count, uint32_t *result);
extern "C" uint32_t write_u64(volatile void *addr, uint32_t count, uint32_t *result);
extern "C" uint32_t write_u128(volatile void *addr, uint32_t count, uint32_t *result);

extern "C" uint32_t read_u8(volatile void *addr, uint32_t count, uint32_t *result);
extern "C" uint32_t read_u16(volatile void *addr, uint32_t count, uint32_t *result);
extern "C" uint32_t read_u32(volatile void *addr, uint32_t count, uint32_t *result);
extern "C" uint32_t read_u64(volatile void *addr, uint32_t count, uint32_t *result);
extern "C" uint32_t read_u128(volatile void *addr, uint32_t count, uint32_t *result);

uint32_t c_write_u32(volatile void *addr, uint32_t count, uint32_t *result);
uint32_t c_read_u32(volatile void *addr, uint32_t count, uint32_t *result);
uint32_t c_write_u8(volatile void *addr, uint32_t count, uint32_t *result);
uint32_t c_read_u8(volatile void *addr, uint32_t count, uint32_t *result);

extern "C" uint32_t copy_memcpy(void *destination, const void *source, uint32_t bytes);
