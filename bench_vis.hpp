
#pragma once
#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>
#include "linear_vis.hpp"
#include "tree_vis.hpp"
#include "sorting.hpp"
#include "ui.hpp"

namespace benchvis
{
using namespace ui;

inline volatile long long g_sink = 0;

struct Row
{
    std::string name, note;
    double build = -1, ins = -1, srch = -1, del = -1;
    bool skipped = false;
};

inline void structureBench()
{
    title("BIG DATA BENCHMARK (data structures)");
    note("Initial data = N even numbers. Searches: 80% exist, 20% don't. Inserts use new odd numbers.");
    int N = (int)askInt("Dataset size N", 1000, 2000000, 100000);
    int Q = (int)askInt("Operations per type (search / insert / delete)", 100, 200000, 5000);
    int sorted = (int)askInt("Data order: 1 = random, 2 = already sorted (ascending)", 1, 2, 1) == 2;
    int Qs = std::min(Q, 1000);

    std::vector<int> init((size_t)N);
    for (int i = 0; i < N; ++i) init[(size_t)i] = 2 * i;
    if (!sorted) std::shuffle(init.begin(), init.end(), rng());
    std::vector<int> skeys((size_t)Q), ikeys((size_t)Q), dkeys((size_t)Q);
    for (auto& k : skeys)
    {
        int i = randInt(0, N - 1);
        k = randInt(0, 99) < 80 ? 2 * i : 2 * i + 1;
    }
    for (auto& k : ikeys) k = 2 * randInt(0, N - 1) + 1;
    for (auto& k : dkeys) k = 2 * randInt(0, N - 1);

    std::vector<Row> rows;
    auto us = [](double ms, int ops)
    {
        return ops ? ms * 1000.0 / ops : 0.0;
    };
    long long acc = 0;

    {

        Row r;
        r.name = "Array (unsorted)";
        r.note = "search/delete scan all (" + std::to_string(Qs) + " ops)";
        adapt::DynamicArray<int> a;
        double t = nowMs();
        for (int x : init) a.push_back(x);
        r.build = nowMs() - t;
        t = nowMs();
        for (int i = 0; i < Q; ++i) a.push_back(ikeys[(size_t)i]);
        r.ins = us(nowMs() - t, Q);
        t = nowMs();
        for (int i = 0; i < Qs; ++i) acc += a.indexOf(skeys[(size_t)i]);
        r.srch = us(nowMs() - t, Qs);
        t = nowMs();
        for (int i = 0; i < Qs; ++i)
        {
            long long p = a.indexOf(dkeys[(size_t)i]);
            if (p >= 0) a.removeAt((size_t)p);
        }
        r.del = us(nowMs() - t, Qs);
        rows.push_back(r);
    }
    {

        Row r;
        r.name = "Sorted Array";
        r.note = "binary search, but insert/delete shift (" + std::to_string(Qs) + " ops)";
        std::vector<int> s = init;
        adapt::quickSort(s);
        adapt::DynamicArray<int> a;
        double t = nowMs();
        for (int x : s) a.push_back(x);
        r.build = nowMs() - t;
        auto lower = [&](int k)
        {
            size_t lo = 0, hi = a.size();
            while (lo < hi)
            {
                size_t m = (lo + hi) / 2;
                if (a[m] < k) lo = m + 1;
                else hi = m;
            }
            return lo;
        };
        t = nowMs();
        for (int i = 0; i < Qs; ++i)
        {
            size_t p = lower(ikeys[(size_t)i]);
            if (p >= a.size() || a[p] != ikeys[(size_t)i]) a.insertAt(p, ikeys[(size_t)i]);
        }
        r.ins = us(nowMs() - t, Qs);
        t = nowMs();
        for (int i = 0; i < Q; ++i)
        {
            size_t p = lower(skeys[(size_t)i]);
            acc += (p < a.size() && a[p] == skeys[(size_t)i]);
        }
        r.srch = us(nowMs() - t, Q);
        t = nowMs();
        for (int i = 0; i < Qs; ++i)
        {
            size_t p = lower(dkeys[(size_t)i]);
            if (p < a.size() && a[p] == dkeys[(size_t)i]) a.removeAt(p);
        }
        r.del = us(nowMs() - t, Qs);
        rows.push_back(r);
    }
    {

        Row r;
        r.name = "Linked List";
        r.note = "O(1) insert at head; search/delete walk the list (" + std::to_string(Qs) + " ops)";
        linvis::VList l(false);
        double t = nowMs();
        for (int x : init) l.pushBack(x);
        r.build = nowMs() - t;
        t = nowMs();
        for (int i = 0; i < Q; ++i) l.pushFront(ikeys[(size_t)i]);
        r.ins = us(nowMs() - t, Q);
        t = nowMs();
        for (int i = 0; i < Qs; ++i) acc += l.indexOf(skeys[(size_t)i]);
        r.srch = us(nowMs() - t, Qs);
        t = nowMs();
        for (int i = 0; i < Qs; ++i)
        {
            long long p = l.indexOf(dkeys[(size_t)i]);
            if (p >= 0) l.removeAt((size_t)p);
        }
        r.del = us(nowMs() - t, Qs);
        rows.push_back(r);
    }
    {

        Row r;
        r.name = "BST";
        if (sorted && N > 30000)
        {
            r.skipped = true;
            r.note = "SKIPPED: sorted input makes a chain (height N) -> building is O(N^2)";
        }
        else
        {
            treevis::VBST b;
            double t = nowMs();
            for (int x : init) b.insert(x);
            r.build = nowMs() - t;
            r.note = "height = " + std::to_string(b.height()) + " (log2 N = " + std::to_string((int)std::ceil(std::log2((double)N))) + ")";
            t = nowMs();
            for (int i = 0; i < Q; ++i) b.insert(ikeys[(size_t)i]);
            r.ins = us(nowMs() - t, Q);
            t = nowMs();
            for (int i = 0; i < Q; ++i) acc += b.find(skeys[(size_t)i]);
            r.srch = us(nowMs() - t, Q);
            t = nowMs();
            for (int i = 0; i < Q; ++i) acc += b.erase(dkeys[(size_t)i]);
            r.del = us(nowMs() - t, Q);
        }
        rows.push_back(r);
    }
    {

        Row r;
        r.name = "Hash Table";
        r.note = "O(1) average, but no ordering / range queries";
        treevis::VHash h(7);
        double t = nowMs();
        for (int x : init) h.insert(x);
        r.build = nowMs() - t;
        t = nowMs();
        for (int i = 0; i < Q; ++i) h.insert(ikeys[(size_t)i]);
        r.ins = us(nowMs() - t, Q);
        t = nowMs();
        for (int i = 0; i < Q; ++i) acc += h.find(skeys[(size_t)i]);
        r.srch = us(nowMs() - t, Q);
        t = nowMs();
        for (int i = 0; i < Q; ++i) acc += h.erase(dkeys[(size_t)i]);
        r.del = us(nowMs() - t, Q);
        rows.push_back(r);
    }
    g_sink = g_sink + acc;

    double bi = 1e18, bs = 1e18, bd = 1e18, bb = 1e18;
    for (auto& r : rows) if (!r.skipped)
        {
            bb = std::min(bb, r.build);
            bi = std::min(bi, r.ins);
            bs = std::min(bs, r.srch);
            bd = std::min(bd, r.del);
        }
    auto cellv = [](double v, double best, bool skipped)
    {
        char b[32];
        if (skipped) std::snprintf(b, sizeof b, "%12s", "-");
        else std::snprintf(b, sizeof b, "%12.3f", v);
        return std::string(v == best && !skipped ? GRN : "") + b + RST;
    };
    std::printf("\n  N = %d, data = %s.  Times are per operation in microseconds (us); build time in ms.\n", N, sorted ? "SORTED" : "random");
    std::printf("  %-18s %12s %12s %12s %12s\n", "Structure", "build (ms)", "insert us", "search us", "delete us");
    std::printf("  %s\n", rep("─", 72).c_str());
    for (auto& r : rows)
        std::cout << "  " << std::string(r.name) << std::string(18 - r.name.size(), ' ') << cellv(r.build, bb, r.skipped) << " "
                  << cellv(r.ins, bi, r.skipped) << " " << cellv(r.srch, bs, r.skipped) << " " << cellv(r.del, bd, r.skipped) << "\n";
    std::cout << "\n  " << GRN << "green" << RST << " = best in that column.\n";
    for (auto& r : rows) std::cout << "   " << DIM << r.name << ": " << r.note << RST << "\n";
    std::cout << "\n  " << CYN << "Try again with 'already sorted' data:" << RST << " the BST turns into a chain and is skipped/slow,\n"
              << "  while the hash table and sorted array do not care. That is the cost of an unbalanced tree\n"
              << "  (real systems use AVL / Red-Black trees to prevent it).\n";
    pause();
}

}
