#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <cstdint>
#include "sorting_algorithms.hpp"

using namespace std::chrono;
using namespace SortPipeline;

template <typename T>
std::vector<T> generate_random(size_t n, T min_val = 0, T max_val = 99999) {
    std::vector<T> data(n);
    std::mt19937 rng(42);
    std::uniform_int_distribution<T> dist(min_val, max_val);
    for (size_t i = 0; i < n; ++i) {
        data[i] = dist(rng);
    }
    return data;
}

void run_bonus_benchmark() {
    std::cout << "========================================\n";
    std::cout << "INNOVATIVE BONUS: 64-bit Memory Bandwidth Bottleneck\n";
    std::cout << "========================================\n";

    const size_t N = 5000000;
    const int NUM_RUNS = 5;

    std::cout << "Generating 5,000,000 numbers for 32-bit vs 64-bit Radix Sort...\n";
    
    auto data_32_orig = generate_random<uint32_t>(N, 0, 99999);
    std::vector<uint64_t> data_64_orig(N);
    for (size_t i = 0; i < N; ++i) {
        data_64_orig[i] = static_cast<uint64_t>(data_32_orig[i]);
    }

    double time_32_ms = 0;
    double time_64_ms = 0;

    // Test A: 32-bit (uint32_t)
    for (int r = 0; r < NUM_RUNS; ++r) {
        auto temp = data_32_orig;
        auto start = high_resolution_clock::now();
        radix_sort(temp);
        auto end = high_resolution_clock::now();
        time_32_ms += duration_cast<microseconds>(end - start).count() / 1000.0;
    }

    // Test B: 64-bit (uint64_t)
    for (int r = 0; r < NUM_RUNS; ++r) {
        auto temp = data_64_orig;
        auto start = high_resolution_clock::now();
        radix_sort(temp);
        auto end = high_resolution_clock::now();
        time_64_ms += duration_cast<microseconds>(end - start).count() / 1000.0;
    }

    double avg_32 = time_32_ms / NUM_RUNS;
    double avg_64 = time_64_ms / NUM_RUNS;
    double ram_32_mb = (N * sizeof(uint32_t)) / (1024.0 * 1024.0);
    double ram_64_mb = (N * sizeof(uint64_t)) / (1024.0 * 1024.0);

    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Dataset N = 5,000,000 (Values 00000 - 99999)\n";
    std::cout << "Test A (uint32_t - 32-bit):  RAM Footprint = " << ram_32_mb << " MB | Avg Time = " << avg_32 << " ms\n";
    std::cout << "Test B (uint64_t - 64-bit):  RAM Footprint = " << ram_64_mb << " MB | Avg Time = " << avg_64 << " ms\n";
    std::cout << "Memory Overhead Ratio:       2.00x (40 MB vs 20 MB)\n";
    std::cout << "Execution Slowdown Overhead: " << (avg_64 / avg_32) << "x slower (" 
              << (100.0 * (avg_64 - avg_32) / avg_32) << "% slowdown due to cache misses & memory bandwidth limit)\n\n";

    // Export CSV
    std::ofstream csv("bonus_results.csv");
    csv << "DataType,Bits,RAM_Footprint_MB,Execution_Time_ms,Relative_Slowdown\n";
    csv << "uint32_t,32," << ram_32_mb << "," << avg_32 << ",1.0\n";
    csv << "uint64_t,64," << ram_64_mb << "," << avg_64 << "," << (avg_64 / avg_32) << "\n";
    csv.close();
}

int main() {
    run_bonus_benchmark();
    return 0;
}
