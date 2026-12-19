    .syntax unified
    .arm
    .fpu neon
    .text

    .balign 32
    .global write_u8
    .type write_u8, %function
write_u8:
    mov     r2, #0
    isb
    mrc     p15, 0, r3, c9, c13, 0
1:  strb    r2, [r0], #1
    add     r2, r2, #1
    subs    r1, r1, #1
    bne     1b
    dsb
    isb
    mrc     p15, 0, r0, c9, c13, 0
    sub     r0, r0, r3
    bx      lr
    .size write_u8, . - write_u8

    .balign 32
    .global write_u16
    .type write_u16, %function
write_u16:
    mov     r2, #0
    isb
    mrc     p15, 0, r3, c9, c13, 0
1:  strh    r2, [r0], #2
    add     r2, r2, #1
    subs    r1, r1, #1
    bne     1b
    dsb
    isb
    mrc     p15, 0, r0, c9, c13, 0
    sub     r0, r0, r3
    bx      lr
    .size write_u16, . - write_u16

    .balign 32
    .global write_u32
    .type write_u32, %function
write_u32:
    mov     r2, #0
    isb
    mrc     p15, 0, r3, c9, c13, 0
1:  str     r2, [r0], #4
    add     r2, r2, #1
    subs    r1, r1, #1
    bne     1b
    dsb
    isb
    mrc     p15, 0, r0, c9, c13, 0
    sub     r0, r0, r3
    bx      lr
    .size write_u32, . - write_u32

    .balign 32
    .global write_u64
    .type write_u64, %function
write_u64:
    mov     r2, #0
    mov     r3, #0
    .balign 32
    isb
    mrc     p15, 0, r12, c9, c13, 0
1:  strd    r2, r3, [r0], #8
    add     r2, r2, #1
    subs    r1, r1, #1
    bne     1b
    dsb
    isb
    mrc     p15, 0, r0, c9, c13, 0
    sub     r0, r0, r12
    bx      lr
    .size write_u64, . - write_u64

    .balign 32
    .global write_u128
    .type write_u128, %function
write_u128:
    vmov.i64 q0, #0
    mov     r2, #1
    mov     r3, #0
    vmov    d2, r2, r3
    .balign 32
    isb
    mrc     p15, 0, r12, c9, c13, 0
1:  vst1.64 {d0-d1}, [r0]!
    vadd.i64 d0, d0, d2
    subs    r1, r1, #1
    bne     1b
    dsb
    isb
    mrc     p15, 0, r0, c9, c13, 0
    sub     r0, r0, r12
    bx      lr
    .size write_u128, . - write_u128
