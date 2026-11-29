
#pragma once
#include <algorithm>
#include <cstdint>
#include <vector>

namespace adapt {


inline void selectionSort(std::vector<int>& a) {
    std::size_t n = a.size();
    for (std::size_t i = 0; i + 1 < n; ++i) {
        std::size_t m = i;
        for (std::size_t j = i + 1; j < n; ++j)
            if (a[j] < a[m]) m = j;
        if (m != i) std::swap(a[i], a[m]);
    }
}


inline void insertionSort(std::vector<int>& a) {
    for (std::size_t i = 1; i < a.size(); ++i) {
        int key = a[i];
        std::size_t j = i;
        while (j > 0 && a[j - 1] > key) { a[j] = a[j - 1]; --j; }
        a[j] = key;
    }
}


namespace detail {
inline void mergeRec(std::vector<int>& a, std::vector<int>& tmp, std::size_t lo, std::size_t hi) {
    if (hi - lo < 2) return;  // [lo, hi)
    std::size_t mid = lo + (hi - lo) / 2;
    mergeRec(a, tmp, lo, mid);
    mergeRec(a, tmp, mid, hi);
    std::size_t i = lo, j = mid, k = lo;
    while (i < mid && j < hi) tmp[k++] = (a[j] < a[i]) ? a[j++] : a[i++];
    while (i < mid) tmp[k++] = a[i++];
    while (j < hi) tmp[k++] = a[j++];
    for (std::size_t x = lo; x < hi; ++x) a[x] = tmp[x];
}
inline void quickRec(std::vector<int>& a, int lo, int hi) {
    while (lo < hi) {
        int p = a[lo + (hi - lo) / 2];
        int i = lo, j = hi;
        while (i <= j) {
            while (a[i] < p) ++i;
            while (a[j] > p) --j;
            if (i <= j) { std::swap(a[i], a[j]); ++i; --j; }
        }

        if (j - lo < hi - i) { quickRec(a, lo, j); lo = i; }
        else { quickRec(a, i, hi); hi = j; }
    }
}
}

inline void mergeSort(std::vector<int>& a) {
    std::vector<int> tmp(a.size());
    detail::mergeRec(a, tmp, 0, a.size());
}

inline void quickSort(std::vector<int>& a) {
    if (a.size() > 1) detail::quickRec(a, 0, (int)a.size() - 1);
}

inline void countingSort(std::vector<int>& a) {
    if (a.size() < 2) return;
    long long mn = *std::min_element(a.begin(), a.end());
    long long mx = *std::max_element(a.begin(), a.end());
    long long range = mx - mn + 1;
    if (range > 20000000LL) { quickSort(a); return; }
    std::vector<std::size_t> cnt((std::size_t)range, 0);
    for (int x : a) ++cnt[(std::size_t)(x - mn)];
    for (std::size_t i = 1; i < cnt.size(); ++i) cnt[i] += cnt[i - 1];
    std::vector<int> out(a.size());
    for (std::size_t i = a.size(); i-- > 0;)
        out[--cnt[(std::size_t)(a[i] - mn)]] = a[i];
    a.swap(out);
}

inline void radixSort(std::vector<int>& a) {
    if (a.size() < 2) return;
    std::vector<int> out(a.size());
    for (int shift = 0; shift < 32; shift += 8) {
        std::size_t cnt[257] = {0};
        auto key = [shift](int x) { return (((std::uint32_t)x ^ 0x80000000u) >> shift) & 255u; };
        for (int x : a) ++cnt[key(x) + 1];
        for (int i = 0; i < 256; ++i) cnt[i + 1] += cnt[i];
        for (int x : a) out[cnt[key(x)]++] = x;
        a.swap(out);
    }
}

struct SortAlgo {
    const char* name;
    void (*fn)(std::vector<int>&);
    const char* complexity;
    bool quadratic;
};

inline std::vector<SortAlgo> allSorts() {
    return {
        {"Selection Sort", selectionSort, "O(n^2)", true},
        {"Insertion Sort", insertionSort, "O(n^2)", true},
        {"Merge Sort", mergeSort, "O(n log n)", false},
        {"Quick Sort", quickSort, "O(n log n) avg", false},
        {"Counting Sort", countingSort, "O(n + k)", false},
        {"Radix Sort", radixSort, "O(d * (n + b))", false},
    };
}

inline bool isSorted(const std::vector<int>& a) {
    for (std::size_t i = 1; i < a.size(); ++i)
        if (a[i - 1] > a[i]) return false;
    return true;
}

}
