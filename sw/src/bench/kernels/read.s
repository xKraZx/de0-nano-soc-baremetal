    .syntax unified
    .arm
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
