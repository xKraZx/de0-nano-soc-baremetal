    .syntax unified
    .arm
    .fpu neon
    .text

    .balign 32
    .global read_u8
    .type read_u8, %function
read_u8:
    push    {r4}
    mov     r3, r2
    mov     r2, #0
    .balign 32
    isb
    mrc     p15, 0, r12, c9, c13, 0
1:  ldrb    r4, [r0], #1
    add     r2, r2, r4
    subs    r1, r1, #1
    bne     1b
    dsb
    isb
    mrc     p15, 0, r0, c9, c13, 0
    sub     r0, r0, r12
    str     r2, [r3]
    pop     {r4}
    bx      lr
    .size read_u8, . - read_u8

    .balign 32
    .global read_u16
    .type read_u16, %function
read_u16:
    push    {r4}
    mov     r3, r2
    mov     r2, #0
    .balign 32
    isb
    mrc     p15, 0, r12, c9, c13, 0
1:  ldrh    r4, [r0], #2
    add     r2, r2, r4
    subs    r1, r1, #1
    bne     1b
    dsb
    isb
    mrc     p15, 0, r0, c9, c13, 0
    sub     r0, r0, r12
    str     r2, [r3]
    pop     {r4}
    bx      lr
    .size read_u16, . - read_u16

    .balign 32
    .global read_u32
    .type read_u32, %function
read_u32:
    push    {r4}
    mov     r3, r2
    mov     r2, #0
    .balign 32
    isb
    mrc     p15, 0, r12, c9, c13, 0
1:  ldr     r4, [r0], #4
    add     r2, r2, r4
    subs    r1, r1, #1
    bne     1b
    dsb
    isb
    mrc     p15, 0, r0, c9, c13, 0
    sub     r0, r0, r12
    str     r2, [r3]
    pop     {r4}
    bx      lr
    .size read_u32, . - read_u32

    .balign 32
    .global read_u64
    .type read_u64, %function
read_u64:
    push    {r4, r5}
    mov     r3, r2
    mov     r2, #0
    .balign 32
    isb
    mrc     p15, 0, r12, c9, c13, 0
1:  ldrd    r4, r5, [r0], #8
    add     r2, r2, r4
    add     r2, r2, r5
    subs    r1, r1, #1
    bne     1b
    dsb
    isb
    mrc     p15, 0, r0, c9, c13, 0
    sub     r0, r0, r12
    str     r2, [r3]
    pop     {r4, r5}
    bx      lr
    .size read_u64, . - read_u64

    .balign 32
    .global read_u128
    .type read_u128, %function
read_u128:
    mov     r3, r2
    vmov.i64 q8, #0
    .balign 32
    isb
    mrc     p15, 0, r12, c9, c13, 0
1:  vld1.64 {d0-d1}, [r0]!
    vadd.i64 q8, q8, q0
    subs    r1, r1, #1
    bne     1b
    dsb
    isb
    mrc     p15, 0, r0, c9, c13, 0
    sub     r0, r0, r12
    vadd.i64 d16, d16, d17
    vmov    r2, r12, d16
    add     r2, r2, r12
    str     r2, [r3]
    bx      lr
    .size read_u128, . - read_u128
