#include <newlib.h>

#include "access_bench.hpp"
#include "copy_bench.hpp"
#include "kernels.hpp"
#include "ref_bench.hpp"
#include "registry.hpp"
#include "targets.hpp"

namespace
{
RefBench ref_n1024("N1024", 1024);

AccessBench h2f_w8("W8", "kernel=asm, strb, 8-bit write", H2F_OCM, write_u8, 1, Direction::Write);
AccessBench h2f_w16("W16", "kernel=asm, strh, 16-bit write", H2F_OCM, write_u16, 2, Direction::Write);
AccessBench h2f_w32("W32", "kernel=asm, str, 32-bit write", H2F_OCM, write_u32, 4, Direction::Write);
AccessBench h2f_w64("W64", "kernel=asm, strd, 64-bit write", H2F_OCM, write_u64, 8, Direction::Write);
AccessBench h2f_w128("W128", "kernel=asm, vst1.64 {d0-d1}, 128-bit write", H2F_OCM, write_u128, 16, Direction::Write);

AccessBench h2f_r8("R8", "kernel=asm, ldrb, 8-bit read", H2F_OCM, read_u8, 1, Direction::Read);
AccessBench h2f_r16("R16", "kernel=asm, ldrh, 16-bit read", H2F_OCM, read_u16, 2, Direction::Read);
AccessBench h2f_r32("R32", "kernel=asm, ldr, 32-bit read", H2F_OCM, read_u32, 4, Direction::Read);
AccessBench h2f_r64("R64", "kernel=asm, ldrd, 64-bit read", H2F_OCM, read_u64, 8, Direction::Read);
AccessBench h2f_r128("R128", "kernel=asm, vld1.64 {d0-d1}, 128-bit read", H2F_OCM, read_u128, 16, Direction::Read);

AccessBench h2f_cw32("CW32", "kernel=C " C_KERNEL_FLAGS ", 32-bit write", H2F_OCM, c_write_u32, 4, Direction::Write);
AccessBench h2f_cr32("CR32", "kernel=C " C_KERNEL_FLAGS ", 32-bit read", H2F_OCM, c_read_u32, 4, Direction::Read);

AccessBench lw_w8("W8", "kernel=asm, strb, 8-bit write", LW_OCM, write_u8, 1, Direction::Write);
AccessBench lw_w16("W16", "kernel=asm, strh, 16-bit write", LW_OCM, write_u16, 2, Direction::Write);
AccessBench lw_w32("W32", "kernel=asm, str, 32-bit write", LW_OCM, write_u32, 4, Direction::Write);

AccessBench lw_r8("R8", "kernel=asm, ldrb, 8-bit read", LW_OCM, read_u8, 1, Direction::Read);
AccessBench lw_r16("R16", "kernel=asm, ldrh, 16-bit read", LW_OCM, read_u16, 2, Direction::Read);
AccessBench lw_r32("R32", "kernel=asm, ldr, 32-bit read", LW_OCM, read_u32, 4, Direction::Read);

AccessBench lw_cw8("CW8", "kernel=C " C_KERNEL_FLAGS ", 8-bit write", LW_OCM, c_write_u8, 1, Direction::Write);
AccessBench lw_cr8("CR8", "kernel=C " C_KERNEL_FLAGS ", 8-bit read", LW_OCM, c_read_u8, 1, Direction::Read);

AccessBench sdram_w8("W8", "kernel=asm, strb, 8-bit write", SDRAM_BUF, write_u8, 1, Direction::Write);
AccessBench sdram_w16("W16", "kernel=asm, strh, 16-bit write", SDRAM_BUF, write_u16, 2, Direction::Write);
AccessBench sdram_w32("W32", "kernel=asm, str, 32-bit write", SDRAM_BUF, write_u32, 4, Direction::Write);

AccessBench sdram_r8("R8", "kernel=asm, ldrb, 8-bit read", SDRAM_BUF, read_u8, 1, Direction::Read);
AccessBench sdram_r16("R16", "kernel=asm, ldrh, 16-bit read", SDRAM_BUF, read_u16, 2, Direction::Read);
AccessBench sdram_r32("R32", "kernel=asm, ldr, 32-bit read", SDRAM_BUF, read_u32, 4, Direction::Read);

CopyBench copy_memcpy_w("MEMCPY_W", "kernel=memcpy (newlib " _NEWLIB_VERSION "), SDRAM to FPGA", H2F_OCM, SDRAM_BUF);
CopyBench copy_memcpy_r("MEMCPY_R", "kernel=memcpy (newlib " _NEWLIB_VERSION "), FPGA to SDRAM", SDRAM_BUF, H2F_OCM);
}

Benchmark *const registry[] = {
    &ref_n1024,
    &h2f_w8,
    &h2f_w16,
    &h2f_w32,
    &h2f_w64,
    &h2f_w128,
    &h2f_r8,
    &h2f_r16,
    &h2f_r32,
    &h2f_r64,
    &h2f_r128,
    &h2f_cw32,
    &h2f_cr32,
    &lw_w8,
    &lw_w16,
    &lw_w32,
    &lw_r8,
    &lw_r16,
    &lw_r32,
    &sdram_w8,
    &sdram_w16,
    &sdram_w32,
    &sdram_r8,
    &sdram_r16,
    &sdram_r32,
    &lw_cw8,
    &lw_cr8,
    &copy_memcpy_w,
    &copy_memcpy_r,
    nullptr
};
