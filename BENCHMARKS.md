# HPS–FPGA data transfer measurements

This branch extends the bare-metal environment described in `README.md` with hardware and software for measuring data transfers between the HPS and the FPGA.

## Measurement hardware

The Platform Designer system (`hw/de0_nano_soc.qsys`) contains the memory used as the transfer target:

| Component | Parameters |
|---|---|
| `onchip_memory2_0` | on-chip RAM (M10K), 4 KiB, 32-bit data, single port, not initialized; slave of the HPS-to-FPGA bridge (`h2f_axi_master`) at offset `0x0`, i.e. at `0xC0000000` in the HPS address map |
| `h2f_ocm_info` | 1-bit output PIO, output not connected, at offset `0x1000` of the HPS-to-FPGA bridge, clocked like the memory; it only provides `H2F_OCM_INFO_FREQ` (memory clock in Hz) in `hw/qsys_headers/hps_0.h` |

All components of the system, including the HPS-to-FPGA bridge, are clocked by `pll_0.outclk0` (50 MHz, generated from the 50 MHz board oscillator `clk_0`, which drives only the PLL reference input). The bridge is 32 bits wide, the same as the memory, so the interconnect contains no width adapters.

The components are held in reset until the PLL is locked: `reset_controller_0` combines the system reset with `~pll_0.locked` (connected in `hw/de0_nano_soc_top.v`).

The other components of the template system (the PIOs and the system ID on the lightweight HPS-to-FPGA bridge) are not used by the measurements.

## Measurement program

At startup the program prints:

* the version of the code it was built from (`git describe --always --dirty`, or `unknown` if git is not available),
* the measurement conditions: MPU clock, memory clock (`H2F_OCM_INFO_FREQ`), the SCTLR (MMU, caches, branch prediction), CPSR (interrupt masks, mode) and PMCR (cycle counter) registers, and the fixed overhead of a cycle-counter measurement.

`git` is optional for a native build. The Docker image marks the mounted repository as safe for git, so the version is also available in the container.
