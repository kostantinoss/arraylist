#include <arraylist/arraylist.hpp>
#include <benchmark/benchmark.h>
#include <random>
#include <numeric>
#include <vector>

using namespace arraylist;

// Benchmark: Append operations
static void BM_Append(benchmark::State& state) {
    for (auto _ : state) {
        ArrayList list;
        for (int i = 0; i < state.range(0); ++i) {
            list.append(i);
        }
        benchmark::DoNotOptimize(list);
    }
}
BENCHMARK(BM_Append)->Range(100, 1000000);

// Benchmark: Sequential read access
static void BM_SequentialRead(benchmark::State& state) {
    ArrayList list;
    for (int i = 0; i < state.range(0); ++i) {
        list.append(i);
    }
    
    for (auto _ : state) {
        volatile int sum = 0;
        for (int i = 0; i < state.range(0); ++i) {
            sum += list[i];
        }
        benchmark::DoNotOptimize(sum);
    }
}
BENCHMARK(BM_SequentialRead)->Range(100, 1000000);

// Benchmark: Random access
static void BM_RandomAccess(benchmark::State& state) {
    ArrayList list;
    for (int i = 0; i < state.range(0); ++i) {
        list.append(i);
    }
    
    std::vector<int> indices(state.range(0));
    std::iota(indices.begin(), indices.end(), 0);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(indices.begin(), indices.end(), gen);
    
    for (auto _ : state) {
        volatile int sum = 0;
        for (int idx : indices) {
            sum += list[idx];
        }
        benchmark::DoNotOptimize(sum);
    }
}
BENCHMARK(BM_RandomAccess)->Range(100, 1000000);

// Benchmark: Copy constructor
static void BM_CopyConstructor(benchmark::State& state) {
    ArrayList list;
    for (int i = 0; i < state.range(0); ++i) {
        list.append(i);
    }
    
    for (auto _ : state) {
        ArrayList list2 = list;
        benchmark::DoNotOptimize(list2);
    }
}
BENCHMARK(BM_CopyConstructor)->Range(100, 1000000);

// Benchmark: Move constructor
static void BM_MoveConstructor(benchmark::State& state) {
    for (auto _ : state) {
        ArrayList list;
        for (int i = 0; i < state.range(0); ++i) {
            list.append(i);
        }
        ArrayList list2 = std::move(list);
        benchmark::DoNotOptimize(list2);
    }
}
BENCHMARK(BM_MoveConstructor)->Range(100, 100000);

// Benchmark: Copy assignment
static void BM_CopyAssignment(benchmark::State& state) {
    ArrayList list;
    for (int i = 0; i < state.range(0); ++i) {
        list.append(i);
    }
    ArrayList list2;
    
    for (auto _ : state) {
        list2 = list;
        benchmark::DoNotOptimize(list2);
    }
}
BENCHMARK(BM_CopyAssignment)->Range(100, 100000);

// Benchmark: Move assignment
static void BM_MoveAssignment(benchmark::State& state) {
    ArrayList list2;
    
    for (auto _ : state) {
        ArrayList list;
        for (int i = 0; i < state.range(0); ++i) {
            list.append(i);
        }
        list2 = std::move(list);
        benchmark::DoNotOptimize(list2);
    }
}
BENCHMARK(BM_MoveAssignment)->Range(100, 100000);

// Benchmark: Single append operation (to measure resize overhead)
static void BM_SingleAppend(benchmark::State& state) {
    for (auto _ : state) {
        ArrayList list;
        list.append(42);
        benchmark::DoNotOptimize(list);
    }
}
BENCHMARK(BM_SingleAppend);

BENCHMARK_MAIN();

