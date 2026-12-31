#pragma once

#include <cstdint>

#include "benchmark.hpp"
#include "targets.hpp"

class CopyBench : public Benchmark
{
public:
    constexpr CopyBench(const char *name, const char *details,
                        const Target &destination, const Target &source)
        : name_(name), details_(details), destination_(destination), source_(source)
    {
    }

    const char *group() const override { return "COPY"; }
    const char *name() const override { return name_; }
    const char *details() const override { return details_; }
    uint32_t target_mhz() const override
    {
        return destination_.mhz != 0 ? destination_.mhz : source_.mhz;
    }
    uint32_t bytes() const override { return destination_.bytes; }
    uint32_t accesses() const override { return destination_.bytes / 4; }

    void prepare(unsigned rep) override;
    uint32_t run() override;
    unsigned verify(unsigned rep) override;

private:
    const char *name_;
    const char *details_;
    const Target &destination_;
    const Target &source_;
};
