#include "kernels.hpp"

namespace
{
inline __attribute__((always_inline)) uint32_t cycles_start()
{
    uint32_t v;
    __asm__ volatile ("isb\n\t"
                      "mrc p15, 0, %0, c9, c13, 0"
                      : "=r"(v) : : "memory");
    return v;
}

inline __attribute__((always_inline)) uint32_t cycles_end()
{
    uint32_t v;
    __asm__ volatile ("dsb\n\t"
                      "isb\n\t"
                      "mrc p15, 0, %0, c9, c13, 0"
                      : "=r"(v) : : "memory");
    return v;
}
}

uint32_t c_write_u32(volatile void *addr, uint32_t count, uint32_t *)
{
    volatile uint32_t *p = static_cast<volatile uint32_t *>(addr);
    const uint32_t start = cycles_start();

    for (uint32_t i = 0; i < count; ++i) {
        p[i] = i;
    }

    return cycles_end() - start;
}

uint32_t c_read_u32(volatile void *addr, uint32_t count, uint32_t *result)
{
    const volatile uint32_t *p = static_cast<const volatile uint32_t *>(addr);
    uint32_t sum = 0;
    const uint32_t start = cycles_start();

    for (uint32_t i = 0; i < count; ++i) {
        sum += p[i];
    }

    const uint32_t end = cycles_end();
    *result = sum;
    return end - start;
}

uint32_t c_write_u8(volatile void *addr, uint32_t count, uint32_t *)
{
    volatile uint8_t *p = static_cast<volatile uint8_t *>(addr);
    const uint32_t start = cycles_start();

    for (uint32_t i = 0; i < count; ++i) {
        p[i] = static_cast<uint8_t>(i);
    }

    return cycles_end() - start;
}

uint32_t c_read_u8(volatile void *addr, uint32_t count, uint32_t *result)
{
    const volatile uint8_t *p = static_cast<const volatile uint8_t *>(addr);
    uint32_t sum = 0;
    const uint32_t start = cycles_start();

    for (uint32_t i = 0; i < count; ++i) {
        sum += p[i];
    }

    const uint32_t end = cycles_end();
    *result = sum;
    return end - start;
}
