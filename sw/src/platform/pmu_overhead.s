    .syntax unified
    .arm
    .text
    .balign 32

    .global pmu_measure_overhead
    .type pmu_measure_overhead, %function
pmu_measure_overhead:
    isb
    mrc     p15, 0, r1, c9, c13, 0
    dsb
    isb
    mrc     p15, 0, r0, c9, c13, 0
    sub     r0, r0, r1
    bx      lr
    .size pmu_measure_overhead, . - pmu_measure_overhead
