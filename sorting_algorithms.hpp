#ifndef SORTING_ALGORITHMS_HPP
#define SORTING_ALGORITHMS_HPP

#include <vector>
#include <cstdint>
#include <cstddef>
#include <stdexcept>

namespace SortPipeline {

/**
 * 1. Insertion Sort: Optimized with element shifting rather than repeated swaps.
 * Time Complexity: Best O(N), Average O(N^2), Worst O(N^2)
 * Space Complexity: O(1)
 */
template <typename T>
void insertion_sort(std::vector<T>& arr) {
    size_t n = arr.size();
    for (size_t i = 1; i < n; ++i) {
        T key = arr[i];
        int j = static_cast<int>(i) - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}

/**
 * 2. Selection Sort: Baseline O(N^2) sorting algorithm.
 * Time Complexity: Best O(N^2), Average O(N^2), Worst O(N^2)
 * Space Complexity: O(1)
 */
template <typename T>
void selection_sort(std::vector<T>& arr) {
    size_t n = arr.size();
    for (size_t i = 0; i < n - 1; ++i) {
        size_t min_idx = i;
        for (size_t j = i + 1; j < n; ++j) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            T temp = arr[i];
            arr[i] = arr[min_idx];
            arr[min_idx] = temp;
        }
    }
}

/**
 * 3. Heap Sort & Max-Heap Data Structure
 * Max-Heap representation in contiguous memory vector.
 */
template <typename T>
class MaxHeap {
public:
    static void heapify_down(std::vector<T>& arr, size_t heap_size, size_t i) {
        size_t largest = i;
        size_t left = 2 * i + 1;
        size_t right = 2 * i + 2;

        if (left < heap_size && arr[left] > arr[largest]) {
            largest = left;
        }
        if (right < heap_size && arr[right] > arr[largest]) {
            largest = right;
        }

        if (largest != i) {
            T temp = arr[i];
            arr[i] = arr[largest];
            arr[largest] = temp;

            heapify_down(arr, heap_size, largest);
        }
    }

    static void build_heap(std::vector<T>& arr) {
        size_t n = arr.size();
        if (n <= 1) return;
        for (int i = static_cast<int>(n / 2) - 1; i >= 0; --i) {
            heapify_down(arr, n, static_cast<size_t>(i));
        }
    }

    static T extract_max(std::vector<T>& arr, size_t& heap_size) {
        if (heap_size == 0) {
            throw std::underflow_error("Heap is empty");
        }
        T max_val = arr[0];
        arr[0] = arr[heap_size - 1];
        arr[heap_size - 1] = max_val;
        heap_size--;
        if (heap_size > 0) {
            heapify_down(arr, heap_size, 0);
        }
        return max_val;
    }

    static void heap_sort(std::vector<T>& arr) {
        size_t n = arr.size();
        if (n <= 1) return;

        build_heap(arr);

        for (size_t i = n - 1; i > 0; --i) {
            T temp = arr[0];
            arr[0] = arr[i];
            arr[i] = temp;

            heapify_down(arr, i, 0);
        }
    }
};

/**
 * 4. Counting Sort: Stable version using frequency array & cumulative sum array.
 */
template <typename T>
void counting_sort_by_digit(std::vector<T>& arr, T exp, T base = 10) {
    size_t n = arr.size();
    if (n <= 1) return;

    std::vector<T> output(n);
    std::vector<size_t> count(static_cast<size_t>(base), 0);

    for (size_t i = 0; i < n; ++i) {
        size_t digit = static_cast<size_t>((arr[i] / exp) % base);
        count[digit]++;
    }

    for (size_t i = 1; i < static_cast<size_t>(base); ++i) {
        count[i] += count[i - 1];
    }

    for (int i = static_cast<int>(n) - 1; i >= 0; --i) {
        size_t digit = static_cast<size_t>((arr[i] / exp) % base);
        output[count[digit] - 1] = arr[static_cast<size_t>(i)];
        count[digit]--;
    }

    for (size_t i = 0; i < n; ++i) {
        arr[i] = output[i];
    }
}

template <typename T>
void counting_sort(std::vector<T>& arr, T max_val) {
    size_t n = arr.size();
    if (n <= 1) return;

    std::vector<T> output(n);
    std::vector<size_t> count(static_cast<size_t>(max_val) + 1, 0);

    for (size_t i = 0; i < n; ++i) {
        count[static_cast<size_t>(arr[i])]++;
    }

    for (size_t i = 1; i <= static_cast<size_t>(max_val); ++i) {
        count[i] += count[i - 1];
    }

    for (int i = static_cast<int>(n) - 1; i >= 0; --i) {
        size_t val = static_cast<size_t>(arr[static_cast<size_t>(i)]);
        output[count[val] - 1] = arr[static_cast<size_t>(i)];
        count[val]--;
    }

    for (size_t i = 0; i < n; ++i) {
        arr[i] = output[i];
    }
}

/**
 * 5. Radix Sort: Base-10 Radix Sort using Counting Sort subroutine.
 */
template <typename T>
void radix_sort(std::vector<T>& arr) {
    if (arr.empty()) return;

    T max_val = arr[0];
    for (size_t i = 1; i < arr.size(); ++i) {
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
    }

    for (T exp = 1; max_val / exp > 0; exp *= 10) {
        counting_sort_by_digit(arr, exp, static_cast<T>(10));
    }
}

} // namespace SortPipeline

#endif // SORTING_ALGORITHMS_HPP
