#pragma once

#include <cstdint>

#include "benchmark.hpp"
#include "targets.hpp"

using AccessKernel = uint32_t (*)(volatile void *addr, uint32_t count, uint32_t *result);

enum class Direction
{
    Write,
    Read,
};

class AccessBench : public Benchmark
{
public:
    constexpr AccessBench(const char *name, const char *details, const Target &target,
                          AccessKernel kernel, uint32_t access_bytes, Direction direction)
        : name_(name), details_(details), target_(target), kernel_(kernel),
          access_bytes_(access_bytes), direction_(direction), result_(0)
    {
    }

    const char *group() const override { return target_.group; }
    const char *name() const override { return name_; }
    const char *details() const override { return details_; }
    uint32_t target_mhz() const override { return target_.mhz; }
    uint32_t bytes() const override { return target_.bytes; }
    uint32_t accesses() const override { return target_.bytes / access_bytes_; }

    bool setup() override;
    void prepare(unsigned rep) override;
    uint32_t run() override;
    unsigned verify(unsigned rep) override;
    void teardown() override;

private:
    uint32_t expected_word(uint32_t offset) const;
    uint32_t expected_sum() const;

    const char *name_;
    const char *details_;
    const Target &target_;
    AccessKernel kernel_;
    uint32_t access_bytes_;
    Direction direction_;
    uint32_t result_;
};
