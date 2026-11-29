#include <cstdio>
#include <iostream>
#include <string>
#include <vector>
#include "bench_vis.hpp"
#include "graph_vis.hpp"
#include "linear_vis.hpp"
#include "sort_vis.hpp"
#include "tree_vis.hpp"
#include "ui.hpp"

using namespace ui;

static std::string padR(const std::string& s, size_t w)
{
    return s.size() >= w ? s : s + std::string(w - s.size(), ' ');
}


static void complexityTables()
{
    title("TIME & SPACE COMPLEXITY");
    struct S
    {
        const char *name, *search, *ins, *del, *space, *use;
    };
    const S rows[] =
    {
        {"Array", "O(n)", "O(n)", "O(n)", "O(n)", "Fast access by index"},
        {"Sorted Array", "O(log n)", "O(n)", "O(n)", "O(n)", "Read-heavy, rarely changes"},
        {"Singly Linked List", "O(n)", "O(1) head", "O(n)", "O(n)", "Many inserts/deletes at the front"},
        {"Doubly Linked List", "O(n)", "O(1) ends", "O(1)*", "O(n)", "Walk both ways, LRU caches"},
        {"Stack", "O(n)", "O(1) push", "O(1) pop", "O(n)", "Undo, brackets, DFS, expressions"},
        {"Queue", "O(n)", "O(1) enq", "O(1) deq", "O(n)", "Scheduling, BFS, buffers"},
        {"BST (average)", "O(log n)", "O(log n)", "O(log n)", "O(n)", "Ordered data, range queries"},
        {"BST (worst: sorted input)", "O(n)", "O(n)", "O(n)", "O(n)", "<- why balancing (AVL) exists"},
        {"Min/Max Heap", "O(n)", "O(log n)", "O(log n) top", "O(n)", "Priority queue, top-k, Dijkstra"},
        {"Hash Table (average)", "O(1)", "O(1)", "O(1)", "O(n)", "Exact-key lookup, fastest"},
        {"Hash Table (worst)", "O(n)", "O(n)", "O(n)", "O(n)", "<- every key collides"},
    };
    std::cout << "\n  " << BOLD << padR("Data structure", 27) << padR("Search", 10) << padR("Insert", 11) << padR("Delete", 14)
              << padR("Space", 7) << "Best for" << RST << "\n  " << rep("─", 104) << "\n";
    for (auto& r : rows)
    {
        bool worst = std::string(r.name).find("worst") != std::string::npos;
        std::cout << "  " << (worst ? RED : GRN) << padR(r.name, 27) << RST << padR(r.search, 10) << padR(r.ins, 11)
                  << padR(r.del, 14) << padR(r.space, 7) << DIM << r.use << RST << "\n";
    }
    note("* O(1) delete in a doubly list only when you already hold the node.");

    std::cout << "\n  " << BOLD << padR("Sorting", 16) << padR("Best", 12) << padR("Average", 12) << padR("Worst", 12) << padR("Space", 10)
              << padR("Stable", 8) << "Use it when" << RST << "\n  " << rep("─", 112) << "\n";
    for (auto& f : sortvis::infos())
        std::cout << "  " << CYN << padR(f.name, 16) << RST << GRN << padR(f.best, 12) << YEL << padR(f.avg, 12) << RED
                  << padR(f.worst, 12) << RST << padR(f.space, 10) << padR(f.stable, 8) << DIM << f.when << RST << "\n";
    note("k = value range, d = digits, b = base (10).  Stable = equal items keep their original order.");

    std::cout << "\n  " << BOLD << padR("Graph algorithm", 28) << padR("Time", 20) << "Notes" << RST << "\n  " << rep("─", 80) << "\n";
    const char* g[][3] = {{"BFS", "O(V+E)", "queue; fewest edges (unweighted)"}, {"DFS", "O(V+E)", "stack; cycles, components, backtracking"},
        {"Dijkstra (heap)", "O((V+E) log V)", "weighted shortest path, no negative weights"},
        {"Topological sort (Kahn)", "O(V+E)", "dependency order, detects circular dependency"},
        {"Linear search", "O(n)", "works on any array"}, {"Binary search", "O(log n)", "array must be sorted"}
    };
    for (auto& r : g) std::cout << "  " << CYN << padR(r[0], 28) << RST << padR(r[1], 20) << DIM << r[2] << RST << "\n";
    pause();
}


static void advisorStructure()
{
    int c = menu({"Back", "Very fast lookup by exact key (ID, username, word)", "Keep data ordered / range queries / min & max",
                  "Fast access by position (index)", "Many inserts and deletes, no index access",
                  "Undo / redo / bracket matching / backtracking", "Process things in arrival order (printer, tasks, BFS)",
                  "Always need the smallest / largest / most urgent item", "Connections, maps, networks, routes",
                  "Huge data stored on disk"}, "What do you need most?");
    if (c == 0) return;
    struct A
    {
        const char *pick, *why, *tradeoff;
    };
    const A a[] =
    {
        {"Hash Table", "Average O(1) search, insert and delete.", "No ordering, no range queries; extra memory; occasional rehash."},
        {"Binary Search Tree (balanced in real life: AVL / Red-Black)", "O(log n) operations and sorted traversal, range queries, min/max.", "Plain BST degrades to O(n) on sorted input - use a balanced tree."},
        {"Array", "O(1) access by index, very cache friendly, compact.", "Insert/delete in the middle is O(n); size changes need resizing."},
        {"Linked List", "O(1) insert/delete when you know the place, no shifting.", "O(n) search, no random access, extra memory for pointers."},
        {"Stack", "LIFO matches 'undo the most recent thing' exactly.", "Only the top is reachable."},
        {"Queue", "FIFO keeps arrival order; O(1) enqueue/dequeue.", "Only the front is reachable."},
        {"Heap (Priority Queue)", "Top item in O(1), insert/extract in O(log n).", "Searching an arbitrary item is O(n); not fully sorted."},
        {"Graph (adjacency list)", "Models relationships; BFS for fewest hops, Dijkstra for cheapest route.", "More complex; memory O(V+E)."},
        {"B-Tree (not implemented here)", "Wide nodes = few disk reads; used by databases and file systems.", "More complex to implement."},
    };
    std::cout << "\n  " << BOLD << GRN << "Use: " << a[c - 1].pick << RST << "\n  Why : " << a[c - 1].why << "\n  " << YEL << "Trade-off: " << RST << a[c - 1].tradeoff << "\n";
    pause();
}

static void advisorSort()
{
    title("WHICH SORT SHOULD I USE?");
    bool tiny = askInt("How many items? 1 = tiny (up to ~30), 2 = more than that", 1, 2, 2) == 1;
    bool nearly = askYes("Is the data already nearly sorted?", false);
    bool smallRange = askYes("Are they whole numbers in a SMALL range (like marks 0-100, ages)?", false);
    bool uniform = askYes("Are the values spread evenly (uniformly) over a range?", false);
    bool fixedWidth = askYes("Are they fixed-width integers / IDs (many digits, huge count)?", false);
    bool stable = askYes("Must equal items keep their original order (stable)?", false);
    bool mem = askYes("Is extra memory OK (O(n))?", true);
    std::string pick, why;
    if (tiny)
    {
        pick = "Insertion Sort";
        why = "Lowest overhead for tiny inputs; O(n) when nearly sorted.";
    }
    else if (nearly)
    {
        pick = "Insertion Sort";
        why = "Nearly sorted data costs only O(n + inversions).";
    }
    else if (smallRange)
    {
        pick = "Counting Sort";
        why = "O(n + k): no comparisons at all when k is small.";
    }
    else if (fixedWidth)
    {
        pick = "Radix Sort";
        why = "O(d(n+b)) beats n log n for many fixed-width integers.";
    }
    else if (uniform)
    {
        pick = "Bucket Sort";
        why = "Uniform data spreads evenly into buckets: O(n + k) on average.";
    }
    else if (stable && mem)
    {
        pick = "Merge Sort";
        why = "Guaranteed O(n log n) AND stable.";
    }
    else if (!mem)
    {
        pick = "Quick Sort";
        why = "In-place (only O(log n) stack) and fastest on average.";
    }
    else
    {
        pick = "Quick Sort (or Merge Sort if you need guaranteed time)";
        why = "Fast on average, in-place; worst case O(n^2) is very rare with a good pivot.";
    }
    std::cout << "\n  " << BOLD << GRN << "Recommended: " << pick << RST << "\n  Why: " << why << "\n";
    note("Tip: confirm it yourself with  Sorting > Compare ALL algorithms  on your kind of data.");
    pause();
}

static void advisorMenu()
{
    for (;;)
    {
        title("SMART ADVISOR");
        int c = menu({"Back", "Which data structure should I use?", "Which sorting algorithm should I use?", "Time & space complexity tables"});
        if (c == 0) return;
        if (c == 1) advisorStructure();
        else if (c == 2) advisorSort();
        else complexityTables();
    }
}

int main()
{
    ui::init();
    for (;;)
    {
        std::cout << "\n" << BOLD << CYN
                  << "  ╔══════════════════════════════════════════════════════════╗\n"
                  << "  ║           ADAPT  -  see every data structure at work     ║\n"
                  << "  ╚══════════════════════════════════════════════════════════╝" << RST << "\n";
        int c = menu({"Exit", "Array", "Linked List  (singly + doubly)", "Stack", "Queue  (simple + circular)",
                      "Binary Search Tree", "Binary Tree", "Heap  (min / max)", "Hash Table", "Graph  (BFS, DFS, Dijkstra, Topological)",
                      "Sorting  (8 algorithms, visual + big data compare)", "Big data benchmark  (structures)",
                      "Smart advisor + complexity tables"}, "Select");
        switch (c)
        {
        case 0:
            std::cout << "Thank You\n";
            return 0;
        case 1:
            linvis::arrayModule();
            break;
        case 2:
            linvis::listModule();
            break;
        case 3:
            linvis::stackModule();
            break;
        case 4:
            linvis::queueModule();
            break;
        case 5:
            treevis::bstModule();
            break;
        case 6:
            treevis::binaryTreeModule();
            break;
        case 7:
            treevis::heapModule();
            break;
        case 8:
            treevis::hashModule();
            break;
        case 9:
            graphvis::graphModule();
            break;
        case 10:
            sortvis::sortMenu();
            break;
        case 11:
            benchvis::structureBench();
            break;
        case 12:
            advisorMenu();
            break;
        }
    }
}
