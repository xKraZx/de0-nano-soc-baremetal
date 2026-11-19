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
 *  - ustawienie wskaźnika stosu na symbol _stack ze skryptu linkera
 *    przed skokiem do _mainCRTStartup,
 *  - usunięty zapis do NSACR (bity 20-21 są w Cortex-A9 zarezerwowane;
 *    program działa w trybie Secure, NSACR dotyczy tylko trybu Non-secure),
 *  - dodana bariera isb po zapisie CPACR, przed dostępem do FPEXC
 *    (wymaganie ARMv7).
 */

    .fpu neon

    .section .vectors, "ax"
    .extern _stack
    .global lowlevel_init
    .global _socfpga_main

lowlevel_init:
    ldr r0, =(0xf << 20)
    mcr p15, 0, r0, c1, c0, 2
    isb
    mov r3, #0x40000000
    vmsr fpexc, r3
    bx lr

_socfpga_main:
    bl lowlevel_init
    ldr r0, =_stack
    bic r0, r0, #7
    mov sp, r0
    b _mainCRTStartup
