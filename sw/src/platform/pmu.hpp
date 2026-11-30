#pragma once

#include <cstdint>

constexpr uint32_t PMU_PMCR_E = 1u << 0;
constexpr uint32_t PMU_PMCR_C = 1u << 2;
constexpr uint32_t PMU_PMCR_D = 1u << 3;
constexpr uint32_t PMU_CYCLE_COUNTER = 1u << 31;

extern "C" uint32_t pmu_measure_overhead();

static inline uint32_t pmu_read_pmcr()
{
    uint32_t v;
    __asm__ volatile ("mrc p15, 0, %0, c9, c12, 0" : "=r"(v));
    return v;
}

static inline void pmu_write_pmcr(uint32_t v)
{
    __asm__ volatile ("mcr p15, 0, %0, c9, c12, 0\n\t"
                      "isb"
                      : : "r"(v) : "memory");
}

static inline void pmu_clear_overflow()
{
    __asm__ volatile ("mcr p15, 0, %0, c9, c12, 3\n\t"
                      "isb"
                      : : "r"(PMU_CYCLE_COUNTER) : "memory");
}

static inline bool pmu_overflowed()
{
    uint32_t v;
    __asm__ volatile ("mrc p15, 0, %0, c9, c12, 3" : "=r"(v));
    return (v & PMU_CYCLE_COUNTER) != 0;
}

static inline void pmu_init()
{
    __asm__ volatile ("mcr p15, 0, %0, c9, c14, 2"
                      : : "r"(PMU_CYCLE_COUNTER));
    pmu_write_pmcr(PMU_PMCR_E | PMU_PMCR_C);
    __asm__ volatile ("mcr p15, 0, %0, c9, c12, 1"
                      : : "r"(PMU_CYCLE_COUNTER));
    pmu_clear_overflow();
}

static inline void pmu_reset()
{
    pmu_write_pmcr(pmu_read_pmcr() | PMU_PMCR_C);
}

static inline uint32_t pmu_read_cycles()
{
    uint32_t v;
    __asm__ volatile ("isb\n\t"
                      "mrc p15, 0, %0, c9, c13, 0"
                      : "=r"(v) : : "memory");
    return v;
}
