#pragma once

#include <cstdint>

#include "benchmark.hpp"
#include "kernels.hpp"

class RefBench : public Benchmark
{
public:
    constexpr RefBench(const char *name, uint32_t iterations)
        : name_(name), iterations_(iterations)
    {
    }

    const char *group() const override { return "REF"; }
    const char *name() const override { return name_; }
    const char *details() const override { return "kernel=asm, loop without memory access"; }
    uint32_t bytes() const override { return 0; }
    uint32_t accesses() const override { return iterations_; }

    uint32_t run() override { return ref_loop(iterations_); }

private:
    const char *name_;
    uint32_t iterations_;
};
