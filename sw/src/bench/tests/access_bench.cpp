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
        const uint32_t value = byte_in_access < 4 ? (access >> (8 * byte_in_access)) & 0xFFu : 0;

        word |= value << (8 * b);
    }

    return word;
}

uint32_t AccessBench::expected_sum() const
{
    const uint32_t mask = access_bytes_ >= 4 ? 0xFFFFFFFFu : (1u << (8 * access_bytes_)) - 1;
    uint32_t sum = 0;

    for (uint32_t access = 0; access < accesses(); ++access) {
        sum += access & mask;
    }

    return sum;
}

bool AccessBench::setup()
{
    if (!target_.bridge) {
        return true;
    }

    return bridge_enable(*target_.bridge) == ALT_E_SUCCESS;
}

void AccessBench::prepare(unsigned)
{
    volatile uint32_t *mem = words(target_.base);
    const bool write = direction_ == Direction::Write;

    for (uint32_t offset = 0; offset < target_.bytes; offset += 4) {
        const uint32_t word = expected_word(offset);
        mem[offset / 4] = write ? ~word : word;
    }

    result_ = 0;
}

uint32_t AccessBench::run()
{
    return kernel_(reinterpret_cast<volatile void *>(target_.base), accesses(), &result_);
}

unsigned AccessBench::verify(unsigned)
{
    if (direction_ == Direction::Read) {
        return result_ == expected_sum() ? 0 : 1;
    }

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
    if (target_.bridge) {
        bridge_disable(*target_.bridge);
    }
}
