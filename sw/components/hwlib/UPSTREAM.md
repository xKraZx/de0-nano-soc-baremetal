# HWLib – pochodzenie

Katalog zawiera część Intel SoC FPGA Hardware Libraries (HWLib) dla
architektury ARMv7-A, ograniczoną do układów Cyclone V SoC i kompilatora GCC.

- Źródło: https://github.com/altera-opensource/intel-socfpga-hwlib
- Katalog źródłowy: `armv7a/hwlib`
- Commit: `05fb502d45de87b9595f3348166df846088dca4c`
  (2023-11-23, tag `rel_master_24.11.03_pr`)
- Licencja: BSD-3-Clause, Copyright 2013-2020 Intel Corporation
  (`License.txt`, skopiowany z katalogu głównego repozytorium źródłowego)

## Zawartość

Dodane zostały tylko `License.txt` i `UPSTREAM.md`.

Zmodyfikowane:

- `include/alt_printf.h` – dodana osłona `extern "C"` dla C++, taka jak
  w pozostałych nagłówkach HWLib (opis zmiany w komentarzu w pliku).

Usunięte z `armv7a/hwlib` (nie dotyczą Cyclone V lub GCC):

- Arria 10: `include/soc_a10/`, `src/hwmgr/soc_a10/`, `src/linkerscripts/arria10-*`
- Ethernet (tylko Arria 10): `alt_ethernet.*`, `alt_eth_phy_ksz9031.*`
- `src/hwmgr/soc_cv_av/alt_clock_manager_init.c` – zegary konfiguruje SPL
- kompilatory ARM: `*_armcc.s`, `*_armclang.s`, `src/linkerscripts/*.scat`
- `doc/`, `tools/`

Pozostałe pliki są identyczne z repozytorium źródłowym.

Do programu trafiają tylko pliki wskazane w `sw/Makefile` (`HWLIB_SRC`);
nieużywany kod usuwa konsolidator (`--gc-sections`). `alt_base.c`,
`alt_base.S` i skrypty linkera nie są kompilowane – zostają jako punkt
odniesienia dla kodu projektu.

## Kod projektu oparty na HWLib

- `sw/src/runtime/startup.s` – kod startowy oparty na
  `src/utils/alt_base.c` z tej biblioteki.

## Weryfikacja zgodności z oryginałem

```bash
git clone https://github.com/altera-opensource/intel-socfpga-hwlib.git
git -C intel-socfpga-hwlib checkout 05fb502d45de87b9595f3348166df846088dca4c
diff -r intel-socfpga-hwlib/armv7a/hwlib sw/components/hwlib
```

`diff` powinien wykazać tylko zmianę w `include/alt_printf.h`, pliki z listy
„Usunięte” oraz `License.txt` i `UPSTREAM.md`.
