#include "copy_bench.hpp"
#include "kernels.hpp"

void CopyBench::prepare(unsigned)
{
    volatile uint32_t *destination = reinterpret_cast<volatile uint32_t *>(destination_.base);
    volatile uint32_t *source = reinterpret_cast<volatile uint32_t *>(source_.base);

    for (uint32_t i = 0; i < destination_.bytes / 4; ++i) {
        source[i] = i;
        destination[i] = ~i;
    }
}

uint32_t CopyBench::run()
{
    return copy_memcpy(reinterpret_cast<void *>(destination_.base),
                       reinterpret_cast<const void *>(source_.base),
                       destination_.bytes);
}

unsigned CopyBench::verify(unsigned)
{
    const volatile uint32_t *destination =
        reinterpret_cast<const volatile uint32_t *>(destination_.base);
    unsigned errors = 0;

    for (uint32_t i = 0; i < destination_.bytes / 4; ++i) {
        if (destination[i] != i) {
            ++errors;
        }
    }

    return errors;
}
