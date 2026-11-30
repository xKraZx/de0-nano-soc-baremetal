#include <cstddef>
#include <cstring>

#include "pmu.hpp"
#include "registry.hpp"
#include "report.hpp"
#include "runner.hpp"

namespace
{
constexpr unsigned REPETITIONS = 100;
constexpr const char *SELECTED_GROUPS = BENCH_GROUPS;

bool group_selected(const char *group)
{
    const char *p = SELECTED_GROUPS;
    const std::size_t length = std::strlen(group);

    if (*p == '\0') {
        return true;
    }

    while (*p != '\0') {
        while (*p == ' ') {
            ++p;
        }

        const char *end = p;
        while (*end != '\0' && *end != ' ') {
            ++end;
        }

        if (static_cast<std::size_t>(end - p) == length &&
            std::strncmp(p, group, length) == 0) {
            return true;
        }

        p = end;
    }

    return false;
}
}

void runner_run_all()
{
    unsigned measurements = 0;
    unsigned errors = 0;

    report_selection(SELECTED_GROUPS, REPETITIONS);
    report_csv_header();

    for (Benchmark *const *entry = registry; *entry != nullptr; ++entry) {
        Benchmark &bench = **entry;

        if (!group_selected(bench.group())) {
            continue;
        }

        if (!bench.setup()) {
            report_setup_failed(bench);
            ++errors;
            bench.teardown();
            continue;
        }

        report_bench(bench);

        for (unsigned rep = 0; rep < REPETITIONS; ++rep) {
            bench.prepare(rep);

            pmu_reset();
            pmu_clear_overflow();

            const uint32_t cycles = bench.run();
            const bool overflow = pmu_overflowed();
            const unsigned data_errors = bench.verify(rep);

            if (overflow) {
                report_error(bench, rep, "cycle counter overflow");
                ++errors;
            } else if (data_errors != 0) {
                report_data_errors(bench, rep, data_errors);
                ++errors;
            } else {
                report_result(bench, rep, cycles);
                ++measurements;
            }
        }

        bench.teardown();
    }

    report_done(measurements, errors);
}
