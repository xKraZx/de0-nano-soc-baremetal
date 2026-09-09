# HPS–FPGA data transfer measurements

This branch extends the bare-metal environment described in `README.md` with hardware and software for measuring data transfers between the HPS and the FPGA.

## Measurement hardware

The Platform Designer system (`hw/de0_nano_soc.qsys`) contains the memory used as the transfer target:

| Component | Parameters |
|---|---|
| `onchip_memory2_0` | on-chip RAM (M10K), 256 KiB, 64-bit data, single port, not initialized; slave of the HPS-to-FPGA bridge (`h2f_axi_master`) at offset `0x0`, i.e. at `0xC0000000` in the HPS address map |

The memory and the HPS-to-FPGA bridge are clocked by `clk_0` (50 MHz board oscillator). The bridge is 64 bits wide.

The other components of the template system (the PIOs and the system ID on the lightweight HPS-to-FPGA bridge) are not used by the measurements.
