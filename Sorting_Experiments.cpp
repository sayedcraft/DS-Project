#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <cstdint>
#include <cassert>
#include "sorting_algorithms.hpp"

using namespace std;
using namespace std::chrono;
using namespace SortPipeline;

// Helper to verify vector is sorted in non-decreasing order
template <typename T>
bool is_sorted_asc(const std::vector<T>& arr) {
    for (size_t i = 1; i < arr.size(); ++i) {
        if (arr[i] < arr[i - 1]) return false;
    }
    return true;
}

// Generate random integers in range [min_val, max_val]
template <typename T>
std::vector<T> generate_random(size_t n, T min_val = 0, T max_val = 99999) {
    std::vector<T> data(n);
    mt19937 rng(42); // fixed seed for reproducibility
    uniform_int_distribution<T> dist(min_val, max_val);
    for (size_t i = 0; i < n; ++i) {
        data[i] = dist(rng);
    }
    return data;
}

// Generate nearly sorted array (sorted except last 2 elements out of place)
template <typename T>
std::vector<T> generate_nearly_sorted(size_t n) {
    std::vector<T> data(n);
    for (size_t i = 0; i < n; ++i) {
        data[i] = static_cast<T>((i + 1) * 10);
    }
    if (n >= 2) {
        data[n - 1] = data[n - 2] - 5; // out of order
    }
    return data;
}

void run_unit_tests() {
    cout << "========================================\n";
    cout << "Running Algorithm Correctness Verification...\n";
    cout << "========================================\n";
    
    std::vector<uint32_t> test_orig = {45, 12, 89, 34, 99, 23, 7, 56, 12, 0};
    
    // 1. Insertion Sort
    auto test1 = test_orig;
    insertion_sort(test1);
    assert(is_sorted_asc(test1));
    cout << "[PASS] Insertion Sort\n";

    // 2. Selection Sort
    auto test2 = test_orig;
    selection_sort(test2);
    assert(is_sorted_asc(test2));
    cout << "[PASS] Selection Sort\n";

    // 3. Heap Sort
    auto test3 = test_orig;
    MaxHeap<uint32_t>::heap_sort(test3);
    assert(is_sorted_asc(test3));
    cout << "[PASS] Heap Sort\n";

    // 4. Counting Sort
    auto test4 = test_orig;
    counting_sort(test4, static_cast<uint32_t>(99));
    assert(is_sorted_asc(test4));
    cout << "[PASS] Counting Sort\n";

    // 5. Radix Sort
    auto test5 = test_orig;
    radix_sort(test5);
    assert(is_sorted_asc(test5));
    cout << "[PASS] Radix Sort\n";

    cout << "All 5 sorting algorithms passed verification!\n\n";
}

void run_phase1_benchmark() {
    cout << "========================================\n";
    cout << "PHASE 1: Micro-Scale (Active Shopping Carts)\n";
    cout << "========================================\n";

    const size_t N = 50;
    const int NUM_RUNS = 10000;

    auto random_data = generate_random<uint32_t>(N, 1, 1000);
    auto nearly_sorted_data = generate_nearly_sorted<uint32_t>(N);

    double insertion_random_us = 0;
    double insertion_nearly_us = 0;
    double selection_random_us = 0;
    double selection_nearly_us = 0;

    // 1. Insertion Sort - Random
    for (int r = 0; r < NUM_RUNS; ++r) {
        auto temp = random_data;
        auto start = high_resolution_clock::now();
        insertion_sort(temp);
        auto end = high_resolution_clock::now();
        insertion_random_us += duration_cast<nanoseconds>(end - start).count() / 1000.0;
    }

    // 2. Insertion Sort - Nearly Sorted
    for (int r = 0; r < NUM_RUNS; ++r) {
        auto temp = nearly_sorted_data;
        auto start = high_resolution_clock::now();
        insertion_sort(temp);
        auto end = high_resolution_clock::now();
        insertion_nearly_us += duration_cast<nanoseconds>(end - start).count() / 1000.0;
    }

    // 3. Selection Sort - Random
    for (int r = 0; r < NUM_RUNS; ++r) {
        auto temp = random_data;
        auto start = high_resolution_clock::now();
        selection_sort(temp);
        auto end = high_resolution_clock::now();
        selection_random_us += duration_cast<nanoseconds>(end - start).count() / 1000.0;
    }

    // 4. Selection Sort - Nearly Sorted
    for (int r = 0; r < NUM_RUNS; ++r) {
        auto temp = nearly_sorted_data;
        auto start = high_resolution_clock::now();
        selection_sort(temp);
        auto end = high_resolution_clock::now();
        selection_nearly_us += duration_cast<nanoseconds>(end - start).count() / 1000.0;
    }

    double avg_ins_rand = insertion_random_us / NUM_RUNS;
    double avg_ins_near = insertion_nearly_us / NUM_RUNS;
    double avg_sel_rand = selection_random_us / NUM_RUNS;
    double avg_sel_near = selection_nearly_us / NUM_RUNS;

    cout << fixed << setprecision(3);
    cout << "Dataset N = " << N << " (Averaged over " << NUM_RUNS << " runs)\n";
    cout << "Insertion Sort - Random Data:       " << avg_ins_rand << " us\n";
    cout << "Insertion Sort - Nearly Sorted Data: " << avg_ins_near << " us\n";
    cout << "Selection Sort - Random Data:       " << avg_sel_rand << " us\n";
    cout << "Selection Sort - Nearly Sorted Data: " << avg_sel_near << " us\n";
    cout << "Speedup of Insertion vs Selection (Nearly Sorted): " << (avg_sel_near / avg_ins_near) << "x faster\n\n";

    // Export CSV
    ofstream csv("phase1_results.csv");
    csv << "Dataset_State,Algorithm,Avg_Time_us\n";
    csv << "Completely Random,Insertion Sort," << avg_ins_rand << "\n";
    csv << "Completely Random,Selection Sort," << avg_sel_rand << "\n";
    csv << "Nearly Sorted,Insertion Sort," << avg_ins_near << "\n";
    csv << "Nearly Sorted,Selection Sort," << avg_sel_near << "\n";
    csv.close();
}

void run_phase2_benchmark() {
    cout << "========================================\n";
    cout << "PHASE 2: The VIP Extraction (Flash Sale)\n";
    cout << "========================================\n";

    const size_t N = 100000;
    const size_t K = 500;
    const int NUM_RUNS = 20;

    double full_heap_sort_ms = 0;
    double top_k_heap_extract_ms = 0;

    for (int r = 0; r < NUM_RUNS; ++r) {
        auto data = generate_random<uint32_t>(N, 1, 1000000);

        // Method 1: Full Heap Sort then take top K
        {
            auto temp = data;
            auto start = high_resolution_clock::now();
            MaxHeap<uint32_t>::heap_sort(temp);
            std::vector<uint32_t> top_k(K);
            for (size_t i = 0; i < K; ++i) {
                top_k[i] = temp[N - 1 - i];
            }
            auto end = high_resolution_clock::now();
            full_heap_sort_ms += duration_cast<microseconds>(end - start).count() / 1000.0;
        }

        // Method 2: build_heap O(N) then extract_max K times O(K log N)
        {
            auto temp = data;
            auto start = high_resolution_clock::now();
            MaxHeap<uint32_t>::build_heap(temp);
            size_t heap_size = N;
            std::vector<uint32_t> top_k(K);
            for (size_t i = 0; i < K; ++i) {
                top_k[i] = MaxHeap<uint32_t>::extract_max(temp, heap_size);
            }
            auto end = high_resolution_clock::now();
            top_k_heap_extract_ms += duration_cast<microseconds>(end - start).count() / 1000.0;
        }
    }

    double avg_full_sort = full_heap_sort_ms / NUM_RUNS;
    double avg_top_k = top_k_heap_extract_ms / NUM_RUNS;

    cout << fixed << setprecision(3);
    cout << "Orders N = " << N << ", Top VIPs K = " << K << " (Averaged over " << NUM_RUNS << " runs)\n";
    cout << "Method 1 (Full Heap Sort + Slice):  " << avg_full_sort << " ms\n";
    cout << "Method 2 (Build Heap + Extract K):  " << avg_top_k << " ms\n";
    cout << "Speedup Factor:                     " << (avg_full_sort / avg_top_k) << "x faster\n";
    cout << "CPU Cycles Saved:                   " << (100.0 * (1.0 - avg_top_k / avg_full_sort)) << "%\n\n";

    // Export CSV
    ofstream csv("phase2_results.csv");
    csv << "Method,Execution_Time_ms,Speedup_Factor\n";
    csv << "Full Heap Sort (O(N log N))," << avg_full_sort << ",1.0\n";
    csv << "Build Heap + Extract K (O(N + K log N))," << avg_top_k << "," << (avg_full_sort / avg_top_k) << "\n";
    csv.close();
}

void run_phase3_benchmark() {
    cout << "========================================\n";
    cout << "PHASE 3: Macro-Scale Routing (End-of-Day Logistics)\n";
    cout << "========================================\n";

    const size_t N_MACRO = 1000000;
    const int NUM_RUNS = 5;

    double heap_sort_ms = 0;
    double radix_sort_ms = 0;

    for (int r = 0; r < NUM_RUNS; ++r) {
        auto data = generate_random<uint32_t>(N_MACRO, 0, 99999);

        // Heap Sort
        {
            auto temp = data;
            auto start = high_resolution_clock::now();
            MaxHeap<uint32_t>::heap_sort(temp);
            auto end = high_resolution_clock::now();
            heap_sort_ms += duration_cast<microseconds>(end - start).count() / 1000.0;
        }

        // Radix Sort
        {
            auto temp = data;
            auto start = high_resolution_clock::now();
            radix_sort(temp);
            auto end = high_resolution_clock::now();
            radix_sort_ms += duration_cast<microseconds>(end - start).count() / 1000.0;
        }
    }

    double avg_heap = heap_sort_ms / NUM_RUNS;
    double avg_radix = radix_sort_ms / NUM_RUNS;

    cout << fixed << setprecision(3);
    cout << "Macro Dataset N = 1,000,000 (5-Digit Postal Codes 00000-99999)\n";
    cout << "Heap Sort Time (O(N log N)): " << avg_heap << " ms\n";
    cout << "Radix Sort Time (O(N)):      " << avg_radix << " ms\n";
    cout << "Radix Speedup over Heap:     " << (avg_heap / avg_radix) << "x faster\n\n";

    // Export CSV
    ofstream csv3("phase3_results.csv");
    csv3 << "Algorithm,Execution_Time_ms,Speedup\n";
    csv3 << "Heap Sort (O(N log N))," << avg_heap << ",1.0\n";
    csv3 << "Radix Sort (O(N))," << avg_radix << "," << (avg_heap / avg_radix) << "\n";
    csv3.close();

    // Scaling sweep
    cout << "Running Dataset Scaling Sweep to Locate Crossover Threshold...\n";
    std::vector<size_t> sizes = {1000, 5000, 10000, 50000, 100000, 250000, 500000, 750000, 1000000};
    ofstream csv_cross("benchmark_crossover.csv");
    csv_cross << "N,HeapSort_ms,RadixSort_ms,Faster_Algorithm\n";

    for (size_t n : sizes) {
        int runs = (n <= 100000) ? 10 : 3;
        double h_ms = 0;
        double r_ms = 0;

        for (int r = 0; r < runs; ++r) {
            auto data = generate_random<uint32_t>(n, 0, 99999);
            
            auto temp_h = data;
            auto s1 = high_resolution_clock::now();
            MaxHeap<uint32_t>::heap_sort(temp_h);
            auto e1 = high_resolution_clock::now();
            h_ms += duration_cast<microseconds>(e1 - s1).count() / 1000.0;

            auto temp_r = data;
            auto s2 = high_resolution_clock::now();
            radix_sort(temp_r);
            auto e2 = high_resolution_clock::now();
            r_ms += duration_cast<microseconds>(e2 - s2).count() / 1000.0;
        }

        double avg_h = h_ms / runs;
        double avg_r = r_ms / runs;
        string winner = (avg_r < avg_h) ? "Radix Sort" : "Heap Sort";

        cout << "N = " << setw(7) << n 
             << " | Heap Sort: " << setw(7) << avg_h << " ms"
             << " | Radix Sort: " << setw(7) << avg_r << " ms"
             << " | Winner: " << winner << "\n";

        csv_cross << n << "," << avg_h << "," << avg_r << "," << winner << "\n";
    }
    csv_cross.close();
    cout << "\n";
}

int main() {
    cout << "=======================================================\n";
    cout << "   E-COMMERCE SORTING EXPERIMENTS (C++ BENCHMARK)    \n";
    cout << "=======================================================\n\n";

    run_unit_tests();
    run_phase1_benchmark();
    run_phase2_benchmark();
    run_phase3_benchmark();

    cout << "=======================================================\n";
    cout << " Main Experiments Completed & CSV Files Exported!      \n";
    cout << "=======================================================\n";

    return 0;
}
