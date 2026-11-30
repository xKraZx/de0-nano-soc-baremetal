#include "access_bench.hpp"
#include "kernels.hpp"
#include "ref_bench.hpp"
#include "registry.hpp"
#include "targets.hpp"

namespace
{
RefBench ref_n1024("N1024", 1024);

AccessBench h2f_w8("W8", "kernel=asm, strb, 8-bit write", H2F_OCM, write_u8, 1);
AccessBench h2f_w16("W16", "kernel=asm, strh, 16-bit write", H2F_OCM, write_u16, 2);
AccessBench h2f_w32("W32", "kernel=asm, str, 32-bit write", H2F_OCM, write_u32, 4);
}

Benchmark *const registry[] = {
    &ref_n1024,
    &h2f_w8,
    &h2f_w16,
    &h2f_w32,
    nullptr
};
