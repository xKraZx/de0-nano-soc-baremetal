#include <alt_printf.h>

#include "cpu.hpp"
#include "report.hpp"

namespace
{
unsigned bit(uint32_t value, unsigned n)
{
    return (value >> n) & 1u;
}
}

void report_selection(const char *groups, unsigned repetitions)
{
    printf("INFO: Bench groups: %s, %u repetitions\n",
           groups[0] != '\0' ? groups : "all", repetitions);
}

void report_csv_header()
{
    printf("# f_mhz,group,test,rep,bytes,accesses,cycles\n");
}

void report_bench(const Benchmark &bench)
{
    uint32_t sctlr = cpu_read_sctlr();

    printf("INFO: bench %s/%s: %s, bytes=%u, accesses=%u, MMU=%u, C=%u\n",
           bench.group(), bench.name(), bench.details(),
           static_cast<unsigned int>(bench.bytes()),
           static_cast<unsigned int>(bench.accesses()),
           bit(sctlr, 0), bit(sctlr, 2));
}

void report_result(const Benchmark &bench, unsigned rep, uint32_t cycles)
{
    printf("%u,%s,%s,%u,%u,%u,%u\n",
           static_cast<unsigned int>(bench.target_mhz()),
           bench.group(), bench.name(), rep,
           static_cast<unsigned int>(bench.bytes()),
           static_cast<unsigned int>(bench.accesses()),
           static_cast<unsigned int>(cycles));
}

void report_error(const Benchmark &bench, unsigned rep, const char *what)
{
    printf("ERROR: bench %s/%s, repetition %u: %s\n",
           bench.group(), bench.name(), rep, what);
}

void report_data_errors(const Benchmark &bench, unsigned rep, unsigned errors)
{
    printf("ERROR: bench %s/%s, repetition %u: %u data errors\n",
           bench.group(), bench.name(), rep, errors);
}

void report_setup_failed(const Benchmark &bench)
{
    printf("ERROR: bench %s/%s: setup failed\n", bench.group(), bench.name());
}

void report_done(unsigned measurements, unsigned errors)
{
    printf("INFO: done, %u measurements, %u errors\n", measurements, errors);
}
