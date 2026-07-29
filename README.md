# E-Commerce Backend Sorting Pipeline

A high-performance C++ backend sorting pipeline and empirical benchmarking system built from scratch for a massive e-commerce fulfillment center.

## Core Features & C++ Algorithms (From Scratch)
Strictly compliant with assignment constraints—**zero use of `std::sort`, `qsort`, or STL sorting algorithms**.

1. **Insertion Sort**: Optimized with element shifting (`arr[j+1] = arr[j]`) instead of repeated swaps.
2. **Selection Sort**: Baseline $O(N^2)$ algorithm for comparisons.
3. **Heap Sort & Max-Heap Class**: Contiguous memory max-heap featuring `build_heap` ($O(N)$), `extract_max` ($O(\log N)$), `heapify_down`, and `heap_sort`.
4. **Counting Sort**: Stable counting sort implementation using frequency and cumulative sum arrays.
5. **Radix Sort**: Base-10 Radix Sort leveraging stable Counting Sort subroutine for each digit position. Supports `uint32_t` and `uint64_t` data types.

## Benchmark Experiments

- **Phase 1: Micro-Scale (Active Shopping Carts)**: $N=50$, Random vs. Nearly Sorted (last 2 out of place). Insertion Sort achieves $O(N)$ best-case behavior (~8.4x speedup over Selection Sort).
- **Phase 2: VIP Extraction (Flash Sale)**: $N=100,000$, extract top $K=500$ priority orders. `build_heap` + 500 `extract_max` calls achieves an **11.5x speedup** and saves **91.3% CPU cycles** over full Heap Sort.
- **Phase 3: Macro-Scale Routing (End-of-Day Logistics)**: $N=1,000,000$ 5-digit postal codes (00000–99999). Radix Sort ($O(d \cdot (N+K))$) completes in **25.2 ms**, beating Heap Sort (**119.3 ms**) by **4.73x**.
- **Bonus Integration: 64-bit Memory Bandwidth Bottleneck**: $N=5,000,000$ numbers. `uint64_t` array (40 MB RAM) incurs a **2.35x execution slowdown (+135% latency)** over `uint32_t` (20 MB RAM) due to L1/L2 cache misses and memory bus saturation.

## Quick Start / Compilation

### Requirements
- C++11 Compiler (`g++` or `clang++` or `cl`)
- Python 3.x with `matplotlib`, `pandas`, and `reportlab`

### Build & Run Pipeline
To run the complete benchmark, generate charts, and build `Executive_Summary.pdf`:

```bash
run_all.bat
```

Or manually:

```bash
# 1. Compile C++ benchmark
g++ -O3 -std=c++11 src/benchmark.cpp -I src -o bin/benchmark.exe

# 2. Run benchmark
bin/benchmark.exe

# 3. Generate charts & PDF summary
python scripts/generate_charts.py
python scripts/generate_pdf.py
```

## Deliverables
- `Executive_Summary.pdf`: Formatted 2-page executive report with embedded charts and technical analysis.
- `ecommerce_sorting_pipeline.zip`: Complete source zip containing C++ implementations, benchmarks, CSV logs, Python visualization scripts, charts, and PDF summary.
