#include "targets.hpp"

namespace
{
constexpr uint32_t SDRAM_BUF_BYTES = 4096;

alignas(SDRAM_BUF_BYTES) uint8_t sdram_buffer[SDRAM_BUF_BYTES];
}

const Target SDRAM_BUF = {
    "SDRAM",
    reinterpret_cast<uintptr_t>(sdram_buffer),
    SDRAM_BUF_BYTES,
    0,
    std::nullopt,
};
