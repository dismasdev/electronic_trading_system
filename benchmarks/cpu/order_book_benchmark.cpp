#include <benchmark/benchmark.h>
#include <cstdint>

static void BM_SimpleCalculation(benchmark::State& state)
{
    for (auto _ : state)
    {
        std::uint64_t result = 0;

        for (std::uint64_t i = 0; i < 1000; ++i)
            result += i;

        benchmark::DoNotOptimize(result);
    }
}

BENCHMARK(BM_SimpleCalculation);

BENCHMARK_MAIN();