#pragma once

#include <cstdint>

class Benchmark
{
public:
    virtual const char *group() const = 0;
    virtual const char *name() const = 0;
    virtual const char *details() const = 0;
    virtual uint32_t target_mhz() const { return 0; }
    virtual uint32_t bytes() const = 0;
    virtual uint32_t accesses() const = 0;

    virtual bool setup() { return true; }
    virtual void prepare(unsigned) {}
    virtual uint32_t run() = 0;
    virtual unsigned verify(unsigned) { return 0; }
    virtual void teardown() {}

protected:
    ~Benchmark() = default;
};
