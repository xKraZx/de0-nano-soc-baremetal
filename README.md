# DE0-Nano-SoC bare-metal

## Overview

This repository provides a bare-metal environment for the **Terasic DE0-Nano-SoC** board
(Intel Cyclone V SoC, 5CSEMA4U23C6). It contains:

* the FPGA design (Quartus Prime Lite 18.1, Platform Designer),
* a bare-metal program for the HPS (ARM Cortex-A9) built on the Intel SoC FPGA Hardware Libraries (HWLib),
* the U-Boot 2023.04 SPL used as the boot loader,
* a script that builds a bootable SD card image.

The FPGA is configured by the HPS program from a bitstream embedded in the program image. Neither Linux nor U-Boot proper is used.

A **Docker-based environment** is provided for a reproducible build, including access to the **Quartus GUI**. Docker is optional.

## Repository layout

| Path | Contents |
|---|---|
| `hw/` | Quartus project, Platform Designer system (`de0_nano_soc.qsys`), top-level Verilog and `Makefile` producing the bitstream (`.rbf`), the HPS handoff files and the address headers (`qsys_headers/`) |
| `sw/main.cpp`, `sw/src/fpga/`, `sw/src/bridge/` | application: FPGA configuration from the HPS, HPS-to-FPGA bridge demo |
| `sw/src/runtime/` | runtime support: startup code, exception vector table, IRQ entry, CPU exception reports, watchdog handling |
| `sw/components/hwlib/` | Intel SoC FPGA HWLib, Cyclone V subset (see `UPSTREAM.md`) |
| `sw/components/de0_nano_soc_baremetal.ld` | linker script |
| `sw/components/uboot_socfpga.tar.gz` | U-Boot 2023.04 sources (unpacked during the build) |
| `sw/components/de0_nano_soc_baremetal.config` | U-Boot SPL configuration fragment |
| `sw/Makefile` | builds the program, the SPL and the combined boot image |
| `build_sdimage.sh` | builds the hardware, the software and the SD card image |
| `Dockerfile`, `Makefile` | Docker environment |

## Boot flow

1. The BootROM loads the SPL from the SD card. Four copies of the SPL (64 KiB each) are stored at the start of an MBR partition of type `0xA2`.
2. The SPL configures clocks, pins and SDRAM using the HPS settings from the Quartus handoff files, reads the program image (legacy U-Boot image at sector `0x200` of the partition), verifies its CRC, loads it at `0x00100000` and jumps to it.
3. The program startup code installs the exception vector table, enables VFP/NEON and initializes the C library. The watchdog started by the BootROM is disabled and the remaining time margin is printed.
4. `main` configures the FPGA through the FPGA Manager and accesses an FPGA register through the HPS-to-FPGA bridge.

## Requirements

### Docker (recommended)

* Linux or macOS host
* Docker Engine (Docker Desktop on macOS) with Buildx
* GNU Make
* For the Quartus GUI only: an X11 server and `xhost` (on macOS: XQuartz)

The image is based on Ubuntu 20.04 and contains Quartus Prime Lite 18.1.0 (Cyclone V device support only) and `gcc-arm-none-eabi` 9.2.1. It is built for `linux/amd64`; on Apple Silicon it runs under emulation.

Building the SD card image does not require root privileges or loop devices.

### Native environment

* Quartus Prime Lite 18.1 with Cyclone V device support; `QUARTUS_ROOTDIR` must point to its `quartus` directory
* `arm-none-eabi-gcc` with newlib (tested with 9.2.1)
* tools required to build U-Boot: `make`, a host C compiler, `bison`, `flex`, `bc`, `libssl-dev`, `python3`
* `sfdisk` (util-linux), `truncate`, `dd`

## Building

### With Docker

From the project root, build the Docker image (downloads Quartus, takes a while) and start a container:

```bash
make build
make run
```

The project directory is mounted in the container as `/project`. Build everything with:

```bash
/project/build_sdimage.sh
```

The Quartus GUI can be started from the container with `quartus`; the container forwards the host display.

`make clean` removes the container and the Docker image.

### Native environment

```bash
export QUARTUS_ROOTDIR=/path/to/intelFPGA_lite/18.1/quartus
./build_sdimage.sh
```

### Build script

`build_sdimage.sh` can be run from any directory. `PROJECT_ROOT` defaults to the directory containing the script. The script:

1. runs `make -C hw all` (Quartus compilation when the Platform Designer system or the top-level Verilog has changed),
2. runs `make -C sw all` (U-Boot SPL, program and boot image),
3. creates `sdcard.img` in the project root.

Main outputs:

| File | Description |
|---|---|
| `hw/de0_nano_soc.rbf` | FPGA bitstream, embedded in the program |
| `sw/build/de0_nano_soc_baremetal.axf` | program (ELF) |
| `sw/build/baremetal-with-spl.sfp` | four SPL copies followed by the program image |
| `sdcard.img` | 20 MiB SD card image: MBR with one 10 MiB partition of type `0xA2` starting at sector 2048, containing `baremetal-with-spl.sfp` |

The parts can also be built separately:

```bash
make -C hw all     # Quartus: bitstream, handoff files, qsys_headers/
make -C sw all     # SPL and program (requires the hw outputs)
make -C sw clean
```

## License

The project is licensed under the GNU General Public License v3.0 (see `LICENCE`).

Third-party components keep their own licenses:

* HWLib – BSD-3-Clause, Intel Corporation (`sw/components/hwlib/License.txt`, origin in `UPSTREAM.md`)
* U-Boot 2023.04 – GPL-2.0+ (license texts inside the archive, `Licenses/`)
* linker script – based on `cycloneV-dk-ram.ld` from Sourcery CodeBench Lite (CodeSourcery, Mentor Graphics); see the file header
* startup code – based on `alt_base.c` from HWLib (BSD-3-Clause); see the file header
