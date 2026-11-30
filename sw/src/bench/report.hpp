#pragma once

#include <cstdint>

#include "benchmark.hpp"

void report_selection(const char *groups, unsigned repetitions);
void report_csv_header();
void report_bench(const Benchmark &bench);
void report_result(const Benchmark &bench, unsigned rep, uint32_t cycles);
void report_error(const Benchmark &bench, unsigned rep, const char *what);
void report_data_errors(const Benchmark &bench, unsigned rep, unsigned errors);
void report_setup_failed(const Benchmark &bench);
void report_done(unsigned measurements, unsigned errors);
