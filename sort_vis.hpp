
#pragma once
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>
#include "sorting.hpp"
#include "ui.hpp"

namespace sortvis
{
using namespace ui;

struct AlgoInfo
{
    const char *name, *best, *avg, *worst, *space, *stable, *when;
};
inline const std::vector<AlgoInfo>& infos()
{
    static const std::vector<AlgoInfo> v =
    {
        {"Bubble Sort", "O(n)", "O(n^2)", "O(n^2)", "O(1)", "Yes", "Only for teaching / tiny or nearly sorted data"},
        {"Selection Sort", "O(n^2)", "O(n^2)", "O(n^2)", "O(1)", "No", "Very few swaps needed (writes are expensive)"},
        {"Insertion Sort", "O(n)", "O(n^2)", "O(n^2)", "O(1)", "Yes", "Small or nearly sorted data, online input"},
        {"Merge Sort", "O(n log n)", "O(n log n)", "O(n log n)", "O(n)", "Yes", "Need guaranteed speed + stability, linked lists, big files"},
        {"Quick Sort", "O(n log n)", "O(n log n)", "O(n^2)", "O(log n)", "No", "Best general purpose in-memory sort, memory is tight"},
        {"Counting Sort", "O(n+k)", "O(n+k)", "O(n+k)", "O(k)", "Yes", "Integers in a SMALL range k (ages, marks, digits)"},
        {"Radix Sort", "O(d(n+b))", "O(d(n+b))", "O(d(n+b))", "O(n+b)", "Yes", "Many fixed-width integers / IDs / phone numbers"},
        {"Bucket Sort", "O(n+k)", "O(n+k)", "O(n^2)", "O(n+k)", "Yes", "Numbers spread UNIFORMLY over a range (e.g. 0..1)"},
    };
    return v;
}


struct Hl
{
    int c1 = -1, c2 = -1, m1 = -1, m2 = -1, piv = -1, lo = -1, hi = -1;
};
inline Hl C(int a, int b = -1)
{
    Hl h;
    h.c1 = a;
    h.c2 = b;
    return h;
}
inline Hl M(int a, int b = -1)
{
    Hl h;
    h.m1 = a;
    h.m2 = b;
    return h;
}

struct Viz
{
    bool live = false, showCmp = true, stepMode = false, autoPlay = true, quit = false, firstFrame = true;
    int delayMs = 250;
    long long cmp = 0, mv = 0;
    std::vector<char> done;
    std::vector<std::string> extra;
    std::string heading;

    void init(size_t n)
    {
        done.assign(n, 0);
        cmp = mv = 0;
        extra.clear();
        firstFrame = true;
        quit = false;
        autoPlay = !stepMode;
    }
    void markDone(int i)
    {
        if (i >= 0 && i < (int)done.size()) done[(size_t)i] = 1;
    }
    void markAll()
    {
        for (auto& d : done) d = 1;
    }

    void frame(const std::vector<int>& a, const Hl& h, const std::string& msg, bool isCmp)
    {
        if (!live || quit) return;
        if (isCmp && !showCmp) return;
        const int H = 8;
        int maxv = 1;
        for (int x : a) maxv = std::max(maxv, x);
        int n = (int)a.size();
        auto state = [&](int i)
        {
            if (i == h.m1 || i == h.m2) return 3;
            if (i == h.c1 || i == h.c2) return 1;
            if (i == h.piv) return 5;
            if (done[(size_t)i]) return 2;
            if (i >= h.lo && i <= h.hi && h.lo >= 0) return 4;
            return 0;
        };
        std::string o;
        o += (firstFrame || stepMode) ? "\x1b[2J\x1b[H" : "\x1b[H";
        firstFrame = false;
        auto line = [&](const std::string& s)
        {
            o += s + "\x1b[K\n";
        };
        line(std::string(BOLD) + CYN + "  " + heading + RST);
        line("");
        for (int r = H; r >= 1; --r)
        {
            std::string s = "  ";
            for (int i = 0; i < n; ++i)
            {
                int hgt = std::max(1, (a[(size_t)i] * H + maxv - 1) / maxv);
                if (hgt >= r) s += std::string(fgOf(state(i))) + "███" + RST + " ";
                else s += "    ";
            }
            line(s);
        }
        std::string vr = "  ", ir = "  ";
        for (int i = 0; i < n; ++i)
        {
            char b[16];
            std::snprintf(b, sizeof b, "%3d ", a[(size_t)i]);
            vr += std::string(fgOf(state(i))) + b + RST;
            std::snprintf(b, sizeof b, "%3d ", i);
            ir += std::string(DIM) + b + RST;
        }
        line(vr);
        line(ir);
        line("");
        line("  " + std::string(YEL) + msg + RST);
        line(std::string("  comparisons: ") + std::to_string(cmp) + "    moves/writes: " + std::to_string(mv));
        for (auto& e : extra) line("  " + std::string(MAG) + e + RST);
        line(std::string(DIM) + "  legend: " + RST + YEL + "yellow" + RST + "=comparing  " + RED + "red" + RST +
             "=swap/write  " + MAG + "magenta" + RST + "=pivot/min  " + BLU + "blue" + RST + "=active range  " + GRN +
             "green" + RST + "=sorted");
        o += "\x1b[J";
        std::cout << o << std::flush;
        if (stepMode && !autoPlay)
        {
            std::cout << DIM << "  [Enter]=next step   a=auto-play   q=finish quickly : " << RST << std::flush;
            std::string s = readLine();
            if (!s.empty() && (s[0] == 'a' || s[0] == 'A')) autoPlay = true;
            if (!s.empty() && (s[0] == 'q' || s[0] == 'Q')) quit = true;
        }
        else sleepMs(delayMs);
    }
};

#define FRM(h, msg, isc) do { if (v.live) v.frame(a, (h), (msg), (isc)); } while (0)
inline std::string S(int x)
{
    return std::to_string(x);
}

// ------------------------------ algorithms ----------------------------------
inline void bubble(Viz& v, std::vector<int>& a)
{
    int n = (int)a.size();
    for (int i = 0; i + 1 < n; ++i)
    {
        bool sw = false;
        for (int j = 0; j + 1 < n - i; ++j)
        {
            ++v.cmp;
            FRM(C(j, j + 1), "compare " + S(a[(size_t)j]) + " and " + S(a[(size_t)j + 1]), true);
            if (a[(size_t)j] > a[(size_t)j + 1])
            {
                std::swap(a[(size_t)j], a[(size_t)j + 1]);
                ++v.mv;
                FRM(M(j, j + 1), "swap (left was bigger)", false);
                sw = true;
            }
        }
        v.markDone(n - 1 - i);
        if (!sw) break;
    }
}

inline void selection(Viz& v, std::vector<int>& a)
{
    int n = (int)a.size();
    for (int i = 0; i + 1 < n; ++i)
    {
        int m = i;
        for (int j = i + 1; j < n; ++j)
        {
            ++v.cmp;
            Hl h;
            h.c1 = j;
            h.piv = m;
            FRM(h, "is " + S(a[(size_t)j]) + " smaller than current minimum " + S(a[(size_t)m]) + " ?", true);
            if (a[(size_t)j] < a[(size_t)m]) m = j;
        }
        if (m != i)
        {
            std::swap(a[(size_t)i], a[(size_t)m]);
            ++v.mv;
            FRM(M(i, m), "put the minimum at position " + S(i), false);
        }
        v.markDone(i);
    }
}

inline void insertion(Viz& v, std::vector<int>& a)
{
    int n = (int)a.size();
    if (n) v.markDone(0);
    for (int i = 1; i < n; ++i)
    {
        int j = i;
        while (j > 0)
        {
            ++v.cmp;
            FRM(C(j - 1, j), "compare " + S(a[(size_t)j - 1]) + " with " + S(a[(size_t)j]), true);
            if (a[(size_t)j - 1] > a[(size_t)j])
            {
                std::swap(a[(size_t)j - 1], a[(size_t)j]);
                ++v.mv;
                FRM(M(j - 1, j), "shift the bigger value right", false);
                --j;
            }
            else break;
        }
        for (int k = 0; k <= i; ++k) v.markDone(k);  // green = sorted prefix
    }
}

inline void mergeRec(Viz& v, std::vector<int>& a, std::vector<int>& tmp, int lo, int hi)    // [lo,hi)
{
    if (hi - lo < 2) return;
    int mid = lo + (hi - lo) / 2;
    mergeRec(v, a, tmp, lo, mid);
    mergeRec(v, a, tmp, mid, hi);
    int i = lo, j = mid, k = lo;
    while (i < mid && j < hi)
    {
        ++v.cmp;
        Hl h = C(i, j);
        h.lo = lo;
        h.hi = hi - 1;
        FRM(h, "merge [" + S(lo) + ".." + S(hi - 1) + "]: compare " + S(a[(size_t)i]) + " and " + S(a[(size_t)j]), true);
        tmp[(size_t)k++] = (a[(size_t)j] < a[(size_t)i]) ? a[(size_t)j++] : a[(size_t)i++];
    }
    while (i < mid) tmp[(size_t)k++] = a[(size_t)i++];
    while (j < hi) tmp[(size_t)k++] = a[(size_t)j++];
    for (int x = lo; x < hi; ++x)
    {
        a[(size_t)x] = tmp[(size_t)x];
        ++v.mv;
        Hl h = M(x);
        h.lo = lo;
        h.hi = hi - 1;
        FRM(h, "write merged value back to position " + S(x), false);
    }
}
inline void mergeSortV(Viz& v, std::vector<int>& a)
{
    std::vector<int> tmp(a.size());
    mergeRec(v, a, tmp, 0, (int)a.size());
}

inline void quickRec(Viz& v, std::vector<int>& a, int lo, int hi)
{
    if (lo >= hi) return;
    int mid = lo + (hi - lo) / 2;
    int p = a[(size_t)mid];
    {
        Hl h;
        h.piv = mid;
        h.lo = lo;
        h.hi = hi;
        FRM(h, "partition [" + S(lo) + ".." + S(hi) + "], pivot = " + S(p), false);
    }
    int i = lo, j = hi;
    while (i <= j)
    {
        for (;;)
        {
            ++v.cmp;
            Hl h = C(i, j);
            h.lo = lo;
            h.hi = hi;
            FRM(h, "left pointer: is " + S(a[(size_t)i]) + " < pivot " + S(p) + " ?", true);
            if (a[(size_t)i] < p) ++i;
            else break;
        }
        for (;;)
        {
            ++v.cmp;
            Hl h = C(i, j);
            h.lo = lo;
            h.hi = hi;
            FRM(h, "right pointer: is " + S(a[(size_t)j]) + " > pivot " + S(p) + " ?", true);
            if (a[(size_t)j] > p) --j;
            else break;
        }
        if (i <= j)
        {
            std::swap(a[(size_t)i], a[(size_t)j]);
            ++v.mv;
            Hl h = M(i, j);
            h.lo = lo;
            h.hi = hi;
            FRM(h, "swap " + S(a[(size_t)j]) + " and " + S(a[(size_t)i]), false);
            ++i;
            --j;
        }
    }
    quickRec(v, a, lo, j);
    quickRec(v, a, i, hi);
}
inline void quickSortV(Viz& v, std::vector<int>& a)
{
    quickRec(v, a, 0, (int)a.size() - 1);
}

inline std::string countsLine(const std::vector<int>& cnt)
{
    std::string s = "count[value]=times:  ";
    int shown = 0;
    for (size_t i = 0; i < cnt.size(); ++i)
        if (cnt[i])
        {
            if (shown++ >= 14)
            {
                s += "...";
                break;
            }
            s += std::to_string(i) + ":" + std::to_string(cnt[i]) + "  ";
        }
    return s;
}
inline void counting(Viz& v, std::vector<int>& a)
{
    int n = (int)a.size();
    if (n < 2) return;
    int maxv = *std::max_element(a.begin(), a.end());
    std::vector<int> cnt((size_t)maxv + 1, 0);
    for (int i = 0; i < n; ++i)
    {
        ++cnt[(size_t)a[(size_t)i]];
        ++v.mv;
        if (v.live)
        {
            v.extra = {countsLine(cnt)};
        }
        FRM(C(i), "count[" + S(a[(size_t)i]) + "]++   (just counting, no comparisons)", false);
    }
    std::vector<int> orig = a;
    for (size_t i = 1; i < cnt.size(); ++i) cnt[i] += cnt[i - 1];  // prefix sums
    if (v.live) v.extra = {"prefix sums: count[x] = how many elements are <= x  => gives the final position"};
    FRM(Hl(), "prefix sums computed; now place elements (from the right => stable)", false);
    std::vector<int> out((size_t)n);
    for (int i = n - 1; i >= 0; --i) out[(size_t)--cnt[(size_t)orig[(size_t)i]]] = orig[(size_t)i];
    for (int i = 0; i < n; ++i)
    {
        a[(size_t)i] = out[(size_t)i];
        ++v.mv;
        FRM(M(i), "output position " + S(i) + " = " + S(out[(size_t)i]), false);
        v.markDone(i);
    }
}

inline void radix(Viz& v, std::vector<int>& a)
{
    int n = (int)a.size();
    if (n < 2) return;
    int maxv = *std::max_element(a.begin(), a.end());
    for (long long exp = 1; maxv / exp > 0; exp *= 10)
    {
        std::vector<int> out((size_t)n), cnt(11, 0);
        for (int i = 0; i < n; ++i)
        {
            int d = (int)((a[(size_t)i] / exp) % 10);
            ++cnt[(size_t)d + 1];
            ++v.mv;
            FRM(C(i), "pass (digit " + S((int)exp) + "s place): " + S(a[(size_t)i]) + " has digit " + S(d), false);
        }
        if (v.live)
        {
            v.extra.clear();
            for (int d = 0; d < 10; ++d)
            {
                std::string s = "digit " + S(d) + ": ";
                for (int x : a) if ((x / exp) % 10 == d) s += S(x) + " ";
                v.extra.push_back(s);
            }
            FRM(Hl(), "elements grouped by this digit (order inside a group is kept = stable)", false);
        }
        for (int d = 0; d < 10; ++d) cnt[(size_t)d + 1] += cnt[(size_t)d];
        for (int i = 0; i < n; ++i) out[(size_t)cnt[(size_t)((a[(size_t)i] / exp) % 10)]++] = a[(size_t)i];
        for (int i = 0; i < n; ++i)
        {
            a[(size_t)i] = out[(size_t)i];
            ++v.mv;
            FRM(M(i), "collect group by group into position " + S(i), false);
        }
    }
    v.extra.clear();
}

inline void bucketSortV(Viz& v, std::vector<int>& a)
{
    int n = (int)a.size();
    if (n < 2) return;
    int maxv = *std::max_element(a.begin(), a.end());
    int nb = std::max(2, (int)std::sqrt((double)n));
    std::vector<std::vector<int>> b((size_t)nb);
    auto show = [&]()
    {
        v.extra.clear();
        for (int k = 0; k < nb; ++k)
        {
            std::string s = "bucket " + S(k) + ": ";
            for (int x : b[(size_t)k]) s += S(x) + " ";
            v.extra.push_back(s);
        }
    };
    for (int i = 0; i < n; ++i)
    {
        int k = (int)((long long)a[(size_t)i] * nb / ((long long)maxv + 1));
        b[(size_t)k].push_back(a[(size_t)i]);
        ++v.mv;
        if (v.live) show();
        FRM(C(i), S(a[(size_t)i]) + " goes to bucket " + S(k) + "  (index = value*" + S(nb) + "/" + S(maxv + 1) + ")", false);
    }
    for (int k = 0; k < nb; ++k)
    {
        auto& x = b[(size_t)k];
        for (size_t i = 1; i < x.size(); ++i)
        {
            int key = x[i];
            size_t j = i;
            while (j > 0)
            {
                ++v.cmp;
                if (x[j - 1] > key)
                {
                    x[j] = x[j - 1];
                    --j;
                    ++v.mv;
                }
                else break;
            }
            x[j] = key;
        }
        if (v.live) show();
        FRM(Hl(), "bucket " + S(k) + " sorted with insertion sort (buckets are tiny)", false);
    }
    int p = 0;
    for (int k = 0; k < nb; ++k)
        for (int x : b[(size_t)k])
        {
            a[(size_t)p] = x;
            ++v.mv;
            FRM(M(p), "concatenate buckets in order -> position " + S(p), false);
            v.markDone(p);
            ++p;
        }
    v.extra.clear();
}

inline void run(int algo, Viz& v, std::vector<int>& a)
{
    v.init(a.size());
    v.heading = infos()[(size_t)algo].name;
    switch (algo)
    {
    case 0:
        bubble(v, a);
        break;
    case 1:
        selection(v, a);
        break;
    case 2:
        insertion(v, a);
        break;
    case 3:
        mergeSortV(v, a);
        break;
    case 4:
        quickSortV(v, a);
        break;
    case 5:
        counting(v, a);
        break;
    case 6:
        radix(v, a);
        break;
    default:
        bucketSortV(v, a);
        break;
    }
    v.markAll();
    if (v.live && !v.quit) v.frame(a, Hl(), "Sorted!", false);
}


inline std::vector<int> chooseData(int maxN, int maxVal, int defN)
{
    for (;;)
    {
        int c = menu({"Cancel", "Type my own numbers", "Random numbers", "Already sorted (best case for some)",
                      "Reverse sorted (worst case for some)", "Nearly sorted", "Many duplicates (few distinct values)"},
                     "Data source");
        if (c == 0) return {};
        if (c == 1) return askList("Enter numbers", 0, maxVal, (size_t)maxN);
        int n = (int)askInt("How many numbers (n)", 2, maxN, defN);
        std::vector<int> a((size_t)n);
        if (c == 2)
        {
            for (auto& x : a) x = randInt(0, maxVal);
        }
        else if (c == 6)
        {
            int k = 5;
            for (auto& x : a) x = randInt(0, k - 1) * (maxVal / k);
        }
        else
        {
            for (int i = 0; i < n; ++i) a[(size_t)i] = (int)((long long)i * maxVal / std::max(1, n - 1));
            if (c == 4) std::reverse(a.begin(), a.end());
            if (c == 5) for (int t = 0; t < std::max(2, n / 20); ++t) std::swap(a[(size_t)randInt(0, n - 1)], a[(size_t)randInt(0, n - 1)]);
        }
        return a;
    }
}

inline void printVec(const std::vector<int>& a, const char* col = GRN)
{
    std::cout << "  " << col << "[";
    for (size_t i = 0; i < a.size(); ++i)
    {
        if (i >= 40)
        {
            std::cout << " ... (" << a.size() << " items)";
            break;
        }
        std::cout << (i ? ", " : "") << a[i];
    }
    std::cout << "]" << RST << "\n";
}

inline void showInfo(int algo)
{
    const auto& f = infos()[(size_t)algo];
    std::cout << "\n  " << BOLD << f.name << RST << "\n"
              << "   Time   best " << GRN << f.best << RST << "  avg " << YEL << f.avg << RST << "  worst " << RED << f.worst << RST << "\n"
              << "   Space  " << f.space << "    Stable: " << f.stable << "\n"
              << "   Use it when: " << CYN << f.when << RST << "\n";
}

inline void visualize()
{
    for (;;)
    {
        std::vector<std::string> items = {"Back"};
        for (auto& f : infos()) items.push_back(std::string(f.name) + DIM + "   (avg " + f.avg + ")" + RST);
        int c = menu(items, "Which sorting algorithm");
        if (c == 0) return;
        std::vector<int> a = chooseData(25, 999, 12);
        if (a.empty()) continue;
        Viz v;
        v.live = true;
        v.stepMode = askInt("Mode: 1 = animation, 2 = step by step (press Enter)", 1, 2, 1) == 2;
        if (!v.stepMode) v.delayMs = (int)askInt("Speed: milliseconds per frame", 20, 2000, 250);
        v.showCmp = askYes("Show every comparison frame? (No = only show moves)", true);
        std::vector<int> before = a;
        run(c - 1, v, a);
        std::cout << "\n  Before: ";
        printVec(before, YEL);
        std::cout << "  After : ";
        printVec(a);
        std::cout << "  This run: " << v.cmp << " comparisons, " << v.mv << " moves/writes (n = " << a.size() << ")\n";
        showInfo(c - 1);
        pause();
    }
}


inline void compareAll()
{
    title("Compare all sorting algorithms (same data)");
    note("Values are whole numbers 0..1,000,000. Type your own numbers (small) or generate big data.");
    std::vector<int> base = chooseData(1000000, 1000000, 10000);
    if (base.empty()) return;
    bool skipQuad = base.size() > 20000;
    if (skipQuad) warn("n > 20000: slow O(n^2) algorithms are skipped (they would take minutes).");
    struct Row
    {
        std::string name;
        double ms;
        long long cmp, mv;
        bool ok, skipped;
    };
    std::vector<Row> rows;
    for (size_t k = 0; k < infos().size(); ++k)
    {
        Row r{infos()[k].name, 0, 0, 0, true, false};
        if (skipQuad && k <= 2)
        {
            r.skipped = true;
            rows.push_back(r);
            continue;
        }
        std::vector<int> a = base;
        Viz v;
        double t0 = nowMs();
        run((int)k, v, a);
        r.ms = nowMs() - t0;
        r.cmp = v.cmp;
        r.mv = v.mv;
        r.ok = adapt::isSorted(a);
        rows.push_back(r);
    }
    double best = 1e18;
    for (auto& r : rows) if (!r.skipped && r.ms < best) best = r.ms;
    std::printf("\n  %-16s %12s %16s %16s  %s\n", "Algorithm", "time (ms)", "comparisons", "moves/writes", "check");
    std::printf("  %s\n", rep("─", 72).c_str());
    for (auto& r : rows)
    {
        if (r.skipped)
        {
            std::printf("  %-16s %s%12s%s\n", r.name.c_str(), DIM, "skipped", RST);
            continue;
        }
        std::printf("  %-16s %s%12.3f%s %16lld %16lld  %s\n", r.name.c_str(), r.ms == best ? GRN : "", r.ms, RST, r.cmp,
                    r.mv, r.ok ? "sorted OK" : "WRONG!");
    }
    std::cout << "\n  " << GRN << "green" << RST << " = fastest.  Try again with different data (sorted / reverse / duplicates)\n"
              << "  and watch how the winner changes. That is exactly why 'which sort is best?' depends on the data.\n";
    pause();
}

inline void sortMenu()
{
    for (;;)
    {
        title("SORTING");
        int c = menu({"Back", "Visualize one algorithm (animation / step by step)",
                      "Compare ALL algorithms on the same data (big data OK)"});
        if (c == 0) return;
        if (c == 1) visualize();
        else compareAll();
    }
}


inline void sortAny(std::vector<int>& a)
{
    bool small = a.size() >= 2 && a.size() <= 25;
    for (int x : a) if (x < 0 || x > 999) small = false;
    if (!small)
    {
        adapt::quickSort(a);
        info("Sorted with Quick Sort (visualizer needs 2..25 numbers in 0..999).");
        return;
    }
    std::vector<std::string> items = {"Quick Sort (silent)"};
    for (auto& f : infos()) items.push_back(f.name);
    int c = menu(items, "Sort with");
    if (c == 0)
    {
        adapt::quickSort(a);
        return;
    }
    Viz v;
    v.live = true;
    v.delayMs = 200;
    run(c - 1, v, a);
    pause();
}

}
