/******************************************************************************
*
* Copyright 2020 Altera Corporation. All Rights Reserved.
*
* Redistribution and use in source and binary forms, with or without
* modification, are permitted provided that the following conditions are met:
*
* 1. Redistributions of source code must retain the above copyright notice,
* this list of conditions and the following disclaimer.
*
* 2. Redistributions in binary form must reproduce the above copyright notice,
* this list of conditions and the following disclaimer in the documentation
* and/or other materials provided with the distribution.
*
* 3. Neither the name of the copyright holder nor the names of its contributors
* may be used to endorse or promote products derived from this software without
* specific prior written permission.
*
* THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
* AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
* IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
* ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
* LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
* CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
* SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
* INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
* CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
* ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
* POSSIBILITY OF SUCH DAMAGE.
*
******************************************************************************/

/*
 * Kod startowy programu bare-metal.
 *
 * Pochodzenie: armv7a/hwlib/src/utils/alt_base.c z repozytorium
 * https://github.com/altera-opensource/intel-socfpga-hwlib
 * (commit 05fb502d45de87b9595f3348166df846088dca4c), licencja BSD-3-Clause
 * (sw/components/hwlib/License.txt).
 *
 * Zmiany względem oryginału:
 *  - kod przeniesiony z bloku __asm__("...") w pliku C do pliku asemblera,
 *  - dodana dyrektywa .fpu (instrukcja vmsr przy asemblacji przez `as`),
 *  - usunięty zapis do NSACR (bity 20-21 są w Cortex-A9 zarezerwowane;
 *    program działa w trybie Secure, NSACR dotyczy tylko trybu Non-secure),
 *  - dodana bariera isb po zapisie CPACR, przed dostępem do FPEXC
 *    (wymaganie ARMv7).
 *
 * Kod własny projektu (nie pochodzi z alt_base.c):
 *  - tablica wektorów wyjątków (_vector_table) wyrównana do 32 B, ustawiana
 *    w VBAR przed wywołaniem _mainCRTStartup; HWLib jest kompilowana
 *    z ALT_INT_PROVISION_VECTOR_SUPPORT=0, więc nie dodaje własnej tablicy
 *    i nie zmienia VBAR,
 *  - wejście IRQ (_irq_entry): zapisuje r0-r3, r12, lr oraz rejestry
 *    VFP/NEON niezachowywane przez wywoływane funkcje (d0-d7, d16-d31,
 *    FPSCR), wywołuje alt_int_handler_irq() z HWLib i wraca do
 *    przerwanego kodu; stos trybu IRQ ustawia alt_int_cpu_init(),
 *  - pozostałe wyjątki (undefined, SVC, prefetch abort, data abort, wektor
 *    nieużywany, FIQ): zapis r0-r12 i lr na stosie trybu wyjątku i wywołanie
 *    exception_report() (src/runtime/exception_report.cpp), która wypisuje opis
 *    wyjątku na UART; program zatrzymuje się w pętli (_exception_hang),
 *  - hardware_init_hook(), którą _mainCRTStartup z newlib wywołuje po
 *    ustawieniu stosów i wyzerowaniu .bss, a przed konstruktorami C++:
 *    wyłączenie watchdogów z raportem zapasu czasu
 *    (watchdog_disable_and_report() w src/runtime/watchdog.cpp – BootROM włącza
 *    watchdog L4WD0, SPL go nie obsługuje) oraz odblokowanie asynchronicznych
 *    data abortów (cpsie a), żeby błędy zgłaszane z opóźnieniem przez
 *    magistralę (np. przez mosty FPGA) nie zostawały niezauważone.
 *
 * Stosy wszystkich trybów (SVC, IRQ, Abort, Undefined, FIQ) ustawia
 * _stack_init z newlib (wywoływana przez _mainCRTStartup) na podstawie
 * symbolu __stack ze skryptu linkera; stos IRQ przestawia następnie
 * alt_int_cpu_init() z HWLib.
 */

    .fpu neon

    .section .vectors, "ax"
    .extern alt_int_handler_irq
    .extern exception_report
    .extern watchdog_disable_and_report
    .global _vector_table
    .global lowlevel_init
    .global _socfpga_main
    .global hardware_init_hook

    .balign 32
_vector_table:
    b _socfpga_main
    b _undef_entry
    b _svc_entry
    b _pabort_entry
    b _dabort_entry
    b _unused_entry
    b _irq_entry
    b _fiq_entry

_irq_entry:
    sub lr, lr, #4
    push {r0-r3, r12, lr}
    vmrs r0, fpscr
    push {r0, r1}
    vpush {d0-d7}
    vpush {d16-d31}
    bl alt_int_handler_irq
    vpop {d16-d31}
    vpop {d0-d7}
    pop {r0, r1}
    vmsr fpscr, r0
    ldm sp!, {r0-r3, r12, pc}^

_undef_entry:
    push {r0-r12, lr}
    mov r0, #1
    b _exception_common

_svc_entry:
    push {r0-r12, lr}
    mov r0, #2
    b _exception_common

_pabort_entry:
    push {r0-r12, lr}
    mov r0, #3
    b _exception_common

_dabort_entry:
    push {r0-r12, lr}
    mov r0, #4
    b _exception_common

_unused_entry:
    push {r0-r12, lr}
    mov r0, #5
    b _exception_common

_fiq_entry:
    push {r0-r12, lr}
    mov r0, #7
    b _exception_common

_exception_common:
    mov r1, sp
    mrs r2, spsr
    bl exception_report

_exception_hang:
    b _exception_hang

lowlevel_init:
    ldr r0, =(0xf << 20)
    mcr p15, 0, r0, c1, c0, 2
    isb
    mov r3, #0x40000000
    vmsr fpexc, r3
    bx lr

_socfpga_main:
    bl lowlevel_init
    mrc p15, 0, r0, c1, c0, 0
    bic r0, r0, #(1 << 13)
    mcr p15, 0, r0, c1, c0, 0
    ldr r0, =_vector_table
    mcr p15, 0, r0, c12, c0, 0
    isb
    b _mainCRTStartup

hardware_init_hook:
    push {r4, lr}
    bl watchdog_disable_and_report
    cpsie a
    pop {r4, pc}
