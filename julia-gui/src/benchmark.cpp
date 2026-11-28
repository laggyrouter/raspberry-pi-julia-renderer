#include "benchmark.h"

#include <chrono>
#include <algorithm>

std::vector<BenchmarkResult> Benchmark::run(
    const JuliaParameters &params)
{
    std::vector<BenchmarkResult> results;

    JuliaParameters testParams = params;

    testParams.zoom = 1.0;

    const int runs = 3;

    double baselineTime = 0.0;

    for (int threads = 1; threads <= 4; threads++) {

        std::vector<double>times;

        JuliaRenderer::render(testParams, threads);

        for (int i = 0; i < runs; i++) {

            auto start = std::chrono::steady_clock::now();

            JuliaRenderer::render(testParams, threads);

            auto end = std::chrono::steady_clock::now();

            double elapsed =
                std::chrono::duration<double, std::milli>(
                   end - start
                ).count();

            times.push_back(elapsed);
        }

        std::sort(times.begin(), times.end());

        double medianTime = times[1];

        if (threads == 1) {
            baselineTime = medianTime;
        }

        double speedup = baselineTime / medianTime;

        double efficiency = speedup / threads * 100;

        results.push_back({
            threads,
            medianTime,
            speedup,
            efficiency,
        });
    }

    return results;
}
