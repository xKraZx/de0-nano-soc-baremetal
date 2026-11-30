    .syntax unified
    .arm
    .text
    .balign 32

    .global ref_loop
    .type ref_loop, %function
ref_loop:
    mov     r2, #0
    isb
    mrc     p15, 0, r3, c9, c13, 0
1:  add     r2, r2, #1
    subs    r0, r0, #1
    bne     1b
    dsb
    isb
    mrc     p15, 0, r0, c9, c13, 0
    sub     r0, r0, r3
    bx      lr
    .size ref_loop, . - ref_loop
