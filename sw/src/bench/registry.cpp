#include "ref_bench.hpp"
#include "registry.hpp"

namespace
{
RefBench ref_n1024("N1024", 1024);
}

Benchmark *const registry[] = {
    &ref_n1024,
    nullptr
};
