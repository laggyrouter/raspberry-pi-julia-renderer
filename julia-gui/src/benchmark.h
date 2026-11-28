#ifndef BENCHMARK_H
#define BENCHMARK_H

#include "julia_renderer.h"
#include <vector>

struct BenchmarkResult {
    int threadCount;
    double renderTime;
    double speedup;
    double efficiency;
};

class Benchmark {
public:
    static std::vector<BenchmarkResult> run(
        const JuliaParameters &params
    );
};

#endif
