# HPS–FPGA data transfer measurements

This branch extends the bare-metal environment described in `README.md` with hardware and software for measuring data transfers between the HPS and the FPGA.

## Measurement hardware

The Platform Designer system (`hw/de0_nano_soc.qsys`) contains the memories used as transfer targets:

| Component | Parameters |
|---|---|
| `onchip_memory2_0` | on-chip RAM (M10K), 4 KiB, 32-bit data, single port, not initialized; slave of the HPS-to-FPGA bridge (`h2f_axi_master`) at offset `0x0`, i.e. at `0xC0000000` in the HPS address map |
| `onchip_memory2_1` | the same as `onchip_memory2_0`; slave of the lightweight HPS-to-FPGA bridge (`h2f_lw_axi_master`) at offset `0x1000`, i.e. at `0xFF201000` in the HPS address map |
| `h2f_ocm_info` | 1-bit output PIO, output not connected, at offset `0x1000` of the HPS-to-FPGA bridge, clocked like the memory; it only provides `H2F_OCM_INFO_FREQ` (memory clock in Hz) in `hw/qsys_headers/hps_0.h` |

All components of the system, including both HPS-to-FPGA bridges, are clocked by `pll_0.outclk0` (50 MHz, generated from the 50 MHz board oscillator `clk_0`, which drives only the PLL reference input), so `H2F_OCM_INFO_FREQ` is also the clock of `onchip_memory2_1`. Both bridges are 32 bits wide, the same as the memories, so the interconnect contains no width adapters.

The components are held in reset until the PLL is locked: `reset_controller_0` combines the system reset with `~pll_0.locked` (connected in `hw/de0_nano_soc_top.v`).

The other components of the template system (the PIOs and the system ID on the lightweight HPS-to-FPGA bridge, offsets `0x0`–`0x37`) are not used by the measurements.

## Measurement program

At startup the program prints:

* the version of the code it was built from (`git describe --always --dirty`, or `unknown` if git is not available),
* the measurement conditions: MPU clock, memory clock (`H2F_OCM_INFO_FREQ`), the SCTLR (MMU, caches, branch prediction), CPSR (interrupt masks, mode) and PMCR (cycle counter) registers, the bridge reset register BRGMODRST of the reset manager (`1` = bridge held in reset, so `H2F = 0` and `LWH2F = 0` confirm that both HPS-to-FPGA bridges are enabled), and the fixed overhead of a cycle-counter measurement.

`git` is optional for a native build. The Docker image marks the mounted repository as safe for git, so the version is also available in the container.

### Selecting measurement groups

By default the program runs all measurement groups. To run only some of them, set `BENCH_GROUPS` to a space-separated list of group names, either for `make -C sw all BENCH_GROUPS="REF H2F"` or in the environment of `build_sdimage.sh` (`BENCH_GROUPS="H2F" ./build_sdimage.sh`). The selection is printed at the start of the measurements.

### Compiler flags of the C kernels

The C kernels (`src/bench/kernels/c_kernels.cpp`) are compiled with the flags in `C_KERNEL_FLAGS` (default `-O0`), e.g. `make -C sw all C_KERNEL_FLAGS=-O2` or `C_KERNEL_FLAGS=-O2 ./build_sdimage.sh`. The flags are added after the common ones, only for this file; the rest of the program, including the assembly kernels, is always compiled with `-O0`. The flags are printed in the description of the C tests (`kernel=C -O2, ...`).

### Log format

Each measurement is repeated 100 times. The results are printed on the serial console as CSV lines after the header

```
# f_mhz,group,test,rep,bytes,accesses,cycles
```

The `printf` implementation of HWLib sends a NUL byte (`\0`) after each string it prints, so a log captured from the serial console contains NUL bytes, mostly at the start of lines. Remove them before parsing the log.

| Column | Meaning |
|---|---|
| `f_mhz` | clock of the memory under test in MHz (`0` for tests without an FPGA memory) |
| `group`, `test` | group and name of the test |
| `rep` | repetition number |
| `bytes` | bytes transferred in one measurement |
| `accesses` | accesses to the memory under test in one measurement |
| `cycles` | CPU cycles counted by the PMU cycle counter |

Before its results each test prints `INFO: bench <group>/<test>: ...` with its description and the MMU and cache state. A rejected measurement (data error, counter overflow) or a failed test setup is reported as an `ERROR:` line instead of a CSV line. The last line is `INFO: done, <n> measurements, <n> errors`.

### Tests

| Group | Test | Kernel | What it measures |
|---|---|---|---|
| `REF` | `N1024` | `ref_loop` (assembly) | the measurement loop without any memory access, 1024 iterations: the cost of the loop and of the cycle-counter reads, to compare with tests using the same loop |
| `H2F` | `W8`, `W16`, `W32` | `write_u8`, `write_u16`, `write_u32` (assembly: `strb`, `strh`, `str`) | writes through the HPS-to-FPGA bridge to the whole on-chip memory `onchip_memory2_0` (4096 B), 8, 16 or 32 bits per access (4096, 2048 or 1024 accesses) |
| `H2F` | `R8`, `R16`, `R32` | `read_u8`, `read_u16`, `read_u32` (assembly: `ldrb`, `ldrh`, `ldr`) | reads through the HPS-to-FPGA bridge of the whole on-chip memory, 8, 16 or 32 bits per access |
| `H2F` | `W64`, `W128` | `write_u64` (assembly: `strd`), `write_u128` (NEON: `vst1.64 {d0-d1}`) | writes through the HPS-to-FPGA bridge to the whole `onchip_memory2_0`, 64 or 128 bits per instruction (512 or 256 accesses), wider than a 32-bit bridge |
| `H2F` | `R64`, `R128` | `read_u64` (assembly: `ldrd`), `read_u128` (NEON: `vld1.64 {d0-d1}`) | reads through the HPS-to-FPGA bridge of the whole `onchip_memory2_0`, 64 or 128 bits per instruction |
| `H2F` | `CW32`, `CR32` | `c_write_u32`, `c_read_u32` (C, `C_KERNEL_FLAGS`) | the same accesses as `W32` and `R32`, by a loop in C through a `volatile uint32_t *` (`p[i] = i`, `sum += p[i]`), with the cycle counter read and the barriers of the assembly kernels; the generated loop depends on the compiler flags |
| `LW` | `W8`, `W16`, `W32`, `R8`, `R16`, `R32` | the same kernels as `H2F` | the same accesses as the `H2F` tests with the same names, through the lightweight HPS-to-FPGA bridge to `onchip_memory2_1` |
| `LW` | `CW8`, `CR8` | `c_write_u8`, `c_read_u8` (C, `C_KERNEL_FLAGS`) | the same accesses as `LW/W8` and `LW/R8`, by a loop in C like in `CW32` and `CR32` (through a `volatile uint8_t *`); run after the `SDRAM` tests |
| `COPY` | `MEMCPY_W`, `MEMCPY_R` | `copy_memcpy` (assembly), calls `memcpy` from newlib | `memcpy` of 4096 B from the SDRAM buffer to `onchip_memory2_0` (`W`) and back (`R`) through the HPS-to-FPGA bridge; `accesses` is the number of 32-bit words copied, not of bus accesses. Before each measurement the source holds word `i` = `i` and the destination its complement; after it, the destination is compared with the source pattern |
| `SDRAM` | `W8`, `W16`, `W32`, `R8`, `R16`, `R32` | the same kernels as `H2F` | the same accesses as the `H2F` tests with the same names, to a 4 KiB buffer in the HPS SDRAM (a static array aligned to 4 KiB, in `.bss`), without a bridge: a reference for the bridge tests. With the MMU disabled these accesses are strongly-ordered, like the accesses through the bridges |

Both HPS-to-FPGA bridges are enabled once, during the initialization of the program after the FPGA is configured, and stay enabled for all tests; the tests do not change the state of the bridges. Before each write measurement the memory (or the SDRAM buffer) is filled with the complement of the expected data; after it, the whole memory is read back and compared. Access number `i` writes the value `i`, truncated or zero-extended to the access width. Before each read measurement the memory is filled with the same pattern; the read kernel adds up the values it reads and the sum is compared with the expected one after the measurement. A mismatch rejects the measurement.

The assembly kernels of the access tests share the same loop (`add`, `subs`, `bne`) and differ only in the memory access instruction, which also advances the address; in the read kernels the `add` accumulates the value read. `read_u64` has a second `add`, so both words loaded by `ldrd` are accumulated. In the 128-bit kernels the `add` is the NEON `vadd.i64`, which increments the value written or accumulates both 64-bit halves of the value read. The cycle counter is read inside the kernel, so the measured code of the assembly kernels contains no function calls and no stack accesses. This does not hold for the C loops (`CW32`, `CR32`, `CW8`, `CR8`), whose code depends on `C_KERNEL_FLAGS`, nor for the `COPY` group: `copy_memcpy` reads the cycle counter around a call of `memcpy` from newlib (linked from the toolchain, not modified), so the measurement includes the call, the code of `memcpy` and its own loop.
