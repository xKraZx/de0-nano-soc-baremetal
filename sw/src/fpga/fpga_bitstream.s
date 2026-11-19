/*
 * Bitstream FPGA (.rbf) dołączany do programu.
 *
 * Plik de0_nano_soc.rbf jest szukany w katalogach podanych asemblerowi
 * przez -I (sw/Makefile: $(PROJECT_ROOT)/hw). Symbole rbf_start i rbf_end
 * wyznaczają początek i koniec danych (używane w fpga_image.cpp); sekcję
 * .rbf umieszcza skrypt linkera.
 */

    .section .rbf, "a"
    .balign 32

    .global rbf_start
    .global rbf_end

rbf_start:
    .incbin "de0_nano_soc.rbf"
rbf_end:
