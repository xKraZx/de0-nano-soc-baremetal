    .syntax unified
    .arm
    .text

    .balign 32
    .global copy_memcpy
    .type copy_memcpy, %function
copy_memcpy:
    push    {r4, lr}
    isb
    mrc     p15, 0, r4, c9, c13, 0
    bl      memcpy
    dsb
    isb
    mrc     p15, 0, r0, c9, c13, 0
    sub     r0, r0, r4
    pop     {r4, pc}
    .size copy_memcpy, . - copy_memcpy
