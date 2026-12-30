#include <alt_clock_manager.h>
#include <alt_printf.h>
#include <hps_0.h>
#include <socal/alt_rstmgr.h>
#include <socal/hps.h>
#include <socal/socal.h>

#include <cstdint>

#include "cpu.hpp"
#include "pmu.hpp"
#include "sysinfo.hpp"

namespace
{
constexpr unsigned OVERHEAD_SAMPLES = 100;

unsigned bit(uint32_t value, unsigned n)
{
    return (value >> n) & 1u;
}
}

void sysinfo_print_build()
{
    printf("INFO: Build: %s\n", BUILD_VERSION);
}

void sysinfo_print_conditions()
{
    alt_freq_t mpu_hz = 0;

    if (alt_clk_freq_get(ALT_CLK_MPU, &mpu_hz) == ALT_E_SUCCESS) {
        printf("INFO: MPU clock: %u Hz\n", static_cast<unsigned int>(mpu_hz));
    } else {
        printf("ERROR: MPU clock frequency unavailable.\n");
    }

    printf("INFO: H2F OCM clock (hps_0.h): %u Hz\n",
           static_cast<unsigned int>(H2F_OCM_INFO_FREQ));

    uint32_t sctlr = cpu_read_sctlr();
    printf("INFO: SCTLR = 0x%08x (M = %u, C = %u, Z = %u, I = %u)\n",
           static_cast<unsigned int>(sctlr),
           bit(sctlr, 0), bit(sctlr, 2), bit(sctlr, 11), bit(sctlr, 12));

    uint32_t cpsr = cpu_read_cpsr();
    printf("INFO: CPSR = 0x%08x (A = %u, I = %u, F = %u, mode = 0x%02x)\n",
           static_cast<unsigned int>(cpsr),
           bit(cpsr, 8), bit(cpsr, 7), bit(cpsr, 6),
           static_cast<unsigned int>(cpsr & 0x1Fu));

    uint32_t pmcr = pmu_read_pmcr();
    printf("INFO: PMCR = 0x%08x (E = %u, D = %u)\n",
           static_cast<unsigned int>(pmcr), bit(pmcr, 0), bit(pmcr, 3));

    uint32_t brgmodrst = alt_read_word(ALT_RSTMGR_BRGMODRST_ADDR);
    printf("INFO: BRGMODRST = 0x%08x (H2F = %u, LWH2F = %u, F2H = %u)\n",
           static_cast<unsigned int>(brgmodrst),
           bit(brgmodrst, ALT_RSTMGR_BRGMODRST_H2F_LSB),
           bit(brgmodrst, ALT_RSTMGR_BRGMODRST_LWH2F_LSB),
           bit(brgmodrst, ALT_RSTMGR_BRGMODRST_F2H_LSB));

    uint32_t min = UINT32_MAX;
    uint32_t max = 0;

    for (unsigned i = 0; i < OVERHEAD_SAMPLES; ++i) {
        uint32_t d = pmu_measure_overhead();

        if (d < min) {
            min = d;
        }
        if (d > max) {
            max = d;
        }
    }

    printf("INFO: PMU measurement overhead (%u samples): min %u, max %u cycles\n",
           OVERHEAD_SAMPLES, static_cast<unsigned int>(min),
           static_cast<unsigned int>(max));
}
