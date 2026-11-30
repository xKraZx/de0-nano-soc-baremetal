#include "access_bench.hpp"
#include "bridges.hpp"

namespace
{
volatile uint32_t *words(uintptr_t base)
{
    return reinterpret_cast<volatile uint32_t *>(base);
}
}

uint32_t AccessBench::expected_word(uint32_t offset) const
{
    uint32_t word = 0;

    for (uint32_t b = 0; b < 4; ++b) {
        const uint32_t byte_offset = offset + b;
        const uint32_t access = byte_offset / access_bytes_;
        const uint32_t byte_in_access = byte_offset % access_bytes_;
        const uint32_t value = (access >> (8 * byte_in_access)) & 0xFFu;

        word |= value << (8 * b);
    }

    return word;
}

bool AccessBench::setup()
{
    return bridge_enable(target_.bridge) == ALT_E_SUCCESS;
}

void AccessBench::prepare(unsigned)
{
    volatile uint32_t *mem = words(target_.base);

    for (uint32_t offset = 0; offset < target_.bytes; offset += 4) {
        mem[offset / 4] = ~expected_word(offset);
    }
}

uint32_t AccessBench::run()
{
    return kernel_(reinterpret_cast<volatile void *>(target_.base), accesses());
}

unsigned AccessBench::verify(unsigned)
{
    volatile uint32_t *mem = words(target_.base);
    unsigned errors = 0;

    for (uint32_t offset = 0; offset < target_.bytes; offset += 4) {
        if (mem[offset / 4] != expected_word(offset)) {
            ++errors;
        }
    }

    return errors;
}

void AccessBench::teardown()
{
    bridge_disable(target_.bridge);
}
