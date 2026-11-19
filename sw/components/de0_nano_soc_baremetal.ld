/*
 * Skrypt linkera programu bare-metal dla DE0-Nano-SoC (Cyclone V SoC).
 *
 * Pochodzenie: oparty na skrypcie cycloneV-dk-ram.ld z Sourcery CodeBench
 * Lite 2016.11-88 (Mentor Graphics), rozprowadzanym z Intel SoC FPGA
 * Embedded Development Suite (SoC EDS) 18.1. Z oryginału pochodzą: regiony
 * MEMORY oraz obsługa .init/.fini, .preinit_array, .init_array,
 * .fini_array i symbole ich granic. Informacja o prawach autorskich
 * i licencja oryginału (bez zmian):
 *
 *   Copyright (c) 2007-2010 CodeSourcery, Inc.
 *   Copyright (c) 2010-2017 Mentor Graphics, Inc.
 *
 *   The authors hereby grant permission to use, copy, modify, distribute,
 *   and license this software and its documentation for any purpose, provided
 *   that existing copyright notices are retained in all copies and that this
 *   notice is included verbatim in any distributions.  No written agreement,
 *   license, or royalty fee is required for any of the authorized uses.
 *   Modifications to this software may be copyrighted by their authors
 *   and need not follow the licensing terms described here, provided that
 *   the new terms are clearly indicated on the first page of each file where
 *   they apply.
 *
 * Zmiany względem oryginału (projekt de0-nano-soc-baremetal):
 *  - usunięte środowisko uruchomieniowe CS3 (__cs3_*, GROUP z libcs3*,
 *    INCLUDE arm-names.inc, tablica regionów __cs3_regions),
 *  - punkt wejścia _socfpga_main i sekcja .vectors na początku obszaru ram,
 *    zgodnie z konwencją HWLib (sw/components/hwlib/src/linkerscripts/
 *    cvav-ddr.ld, sw/src/startup.s); sekcja wyrównana do 32 B (wymaganie
 *    VBAR dla tablicy wektorów),
 *  - nowy układ sekcji z symbolami granic (__text_start, __rodata_start,
 *    __data_start itd.), osobne sekcje .ARM.extab i .ARM.exidx,
 *  - bitstream FPGA (sekcja .rbf, sw/src/fpga/fpga_bitstream.s) na początku
 *    .data z wyrównaniem do 32 B,
 *  - stos 10 MiB na końcu obszaru ram (_stack), granica sterty __heap_limit,
 *  - długość obszaru ram 1007M (oryginał: 1023M).
 */

OUTPUT_FORMAT("elf32-littlearm", "elf32-bigarm",
              "elf32-littlearm")

OUTPUT_ARCH(arm)
ENTRY(_socfpga_main)

MEMORY
{
    boot_rom (rx)  : ORIGIN = 0xfffd0000, LENGTH = 64K
    oc_ram   (rwx) : ORIGIN = 0xffff0000, LENGTH = 64K
    ram      (rwx) : ORIGIN = 0x00100000, LENGTH = 1007M
}

SECTIONS
{
    /*
     * Vector table
     */

    . = ORIGIN(ram);

    .vector ALIGN(32) :
    {
        __vector_start = .;
        KEEP(*(.vectors))
        KEEP(*(.vectors.*))
        __vector_end = .;
    } > ram


    /*
     * Code
     */

    .text ALIGN(4) :
    {
        __text_start = .;

        *(.text)
        *(.text.*)
        *(.stub)
        *(.gnu.linkonce.t.*)

        *(.glue_7t)
        *(.glue_7)
        *(.vfp11_veneer)

        __text_end = .;
    } > ram


    /*
     * ARM exception/unwind information
     */

    .ARM.extab ALIGN(4) :
    {
        *(.ARM.extab*)
        *(.gnu.linkonce.armextab.*)
    } > ram

    .ARM.exidx ALIGN(4) :
    {
        __exidx_start = .;

        KEEP(*(SORT(.ARM.exidx*)))
        KEEP(*(SORT(.gnu.linkonce.armexidx.*)))

        __exidx_end = .;
    } > ram


    /*
     * EH information
     */

    .eh_frame_hdr ALIGN(4) :
    {
        KEEP(*(.eh_frame_hdr))
    } > ram

    .eh_frame ALIGN(4) :
    {
        KEEP(*(.eh_frame))
        KEEP(*(.eh_frame.*))
    } > ram


    /*
     * Read-only data
     */

    .rodata ALIGN(4) :
    {
        __rodata_start = .;

        *(.rodata)
        *(.rodata.*)
        *(.gnu.linkonce.r.*)

        __rodata_end = .;
    } > ram


    /*
     * Exception tables
     */

    .gcc_except_table ALIGN(4) :
    {
        *(.gcc_except_table)
        *(.gcc_except_table.*)
    } > ram


    /*
     * C/C++ initialization
     */

    .init ALIGN(4) :
    {
        KEEP(*(.init))
    } > ram

    .fini ALIGN(4) :
    {
        KEEP(*(.fini))
    } > ram

    .preinit_array ALIGN(4) :
    {
        __preinit_array_start = .;
        KEEP(*(.preinit_array))
        __preinit_array_end = .;
    } > ram

    .init_array ALIGN(4) :
    {
        __init_array_start = .;

        KEEP(*(SORT(.init_array.*)))
        KEEP(*(.init_array))

        __init_array_end = .;
    } > ram

    .fini_array ALIGN(4) :
    {
        __fini_array_start = .;

        KEEP(*(.fini_array))
        KEEP(*(SORT(.fini_array.*)))

        __fini_array_end = .;
    } > ram


    /*
     * Legacy C++ constructors
     */

    .ctors ALIGN(4) :
    {
        KEEP(*crtbegin.o(.ctors))
        KEEP(*(EXCLUDE_FILE(*crtend.o) .ctors))
        KEEP(*(SORT(.ctors.*)))
        KEEP(*(.ctors))
    } > ram

    .dtors ALIGN(4) :
    {
        KEEP(*crtbegin.o(.dtors))
        KEEP(*(EXCLUDE_FILE(*crtend.o) .dtors))
        KEEP(*(SORT(.dtors.*)))
        KEEP(*(.dtors))
    } > ram


    /*
     * Initialized data
     */

    .data ALIGN(8) :
    {
        __data_start = .;

        . = ALIGN(32);
        KEEP(*(.rbf))
        . = ALIGN(8);

        *(.data)
        *(.data.*)
        *(.gnu.linkonce.d.*)

        *(.sdata)
        *(.sdata.*)
        *(.gnu.linkonce.s.*)

        *(.got.plt)
        *(.got)

        __data_end = .;
    } > ram

    _edata = .;
    PROVIDE(edata = .);


    /*
     * Uninitialized data
     */

    .bss ALIGN(8) :
    {
        __bss_start = .;
        __bss_start__ = .;

        *(.sbss)
        *(.sbss.*)
        *(.scommon)

        *(.bss)
        *(.bss.*)

        *(COMMON)

        . = ALIGN(8);

        __bss_end = .;
        __bss_end__ = .;
    } > ram

    _end = .;
    __end = .;
    __end__ = .;

    PROVIDE(end = .);


    /*
     * Stack at the end of RAM
     */

    _stack = ORIGIN(ram) + LENGTH(ram);

    PROVIDE(__stack = _stack);

    _stack_end = _stack - 10M;
    PROVIDE(__stack_end = _stack_end);

    _heap_limit = _stack_end;
    PROVIDE(__heap_limit = _heap_limit);

    /*
     * Debug information
     */

    .debug_info 0 :
    {
        *(.debug_info)
        *(.gnu.linkonce.wi.*)
    }

    .debug_abbrev 0 : { *(.debug_abbrev) }
    .debug_line   0 : { *(.debug_line) }
    .debug_frame  0 : { *(.debug_frame) }
    .debug_str    0 : { *(.debug_str) }
    .debug_loc    0 : { *(.debug_loc) }
    .debug_ranges 0 : { *(.debug_ranges) }

    .stab 0 (NOLOAD) : { *(.stab) }
    .stabstr 0 (NOLOAD) : { *(.stabstr) }

    .comment 0 : { *(.comment) }

    .ARM.attributes 0 :
    {
        KEEP(*(.ARM.attributes))
    }

    /DISCARD/ :
    {
        *(.note.GNU-stack)
    }
}
