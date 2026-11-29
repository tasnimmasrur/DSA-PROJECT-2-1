
#pragma once
#include <string>
#include <vector>
#include "graph_search.hpp"
#include "ui.hpp"

namespace graphvis
{
using namespace ui;
using adapt::Graph;

inline std::string listStr(const adapt::DynamicArray<int>& a, size_t from = 0)
{
    std::string s = "[";
    for (size_t i = from; i < a.size(); ++i) s += (i > from ? ", " : "") + std::to_string(a[i]);
    return s + "]";
}

inline void showGraph(const Graph& g)
{
    std::cout << "\n  " << BOLD << (g.directed() ? "Directed" : "Undirected") << " graph" << RST << "   nodes = " << g.nodes() << "\n\n";
    std::cout << "  " << CYN << "Adjacency list" << RST << "  (node: neighbour(weight) ...)\n";
    for (int u = 0; u < g.nodes(); ++u)
    {
        std::cout << "   " << YEL << u << RST << " ─▶ ";
        for (const auto& e : g.neighbors(u)) std::cout << GRN << e.to << RST << DIM << "(" << e.w << ")" << RST << "  ";
        if (g.neighbors(u).empty()) std::cout << DIM << "∅" << RST;
        std::cout << "\n";
    }
    if (g.nodes() <= 12)
    {
        std::cout << "\n  " << CYN << "Adjacency matrix" << RST << "  (weight, · = no edge)\n     ";
        for (int v = 0; v < g.nodes(); ++v) std::cout << DIM << ctr(std::to_string(v), 4) << RST;
        std::cout << "\n";
        for (int u = 0; u < g.nodes(); ++u)
        {
            std::cout << "   " << DIM << ctr(std::to_string(u), 2) << RST << " ";
            for (int v = 0; v < g.nodes(); ++v)
            {
                long long w = -1;
                for (const auto& e : g.neighbors(u)) if (e.to == v) w = e.w;
                if (w < 0) std::cout << DIM << ctr("·", 4) << RST;
                else std::cout << GRN << ctr(std::to_string(w), 4) << RST;
            }
            std::cout << "\n";
        }
    }
}

inline void sample(Graph& g, int which)
{
    if (which == 1)
    {
        g = Graph(6, false);
        int e[][3] = {{0, 1, 7}, {0, 2, 9}, {0, 5, 14}, {1, 2, 10}, {1, 3, 15}, {2, 3, 11}, {2, 5, 2}, {3, 4, 6}, {4, 5, 9}};
        for (auto& x : e) g.addEdge(x[0], x[1], x[2]);
    }
    else
    {
        g = Graph(6, true);
        int e[][2] = {{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}, {2, 5}, {5, 4}};
        for (auto& x : e) g.addEdge(x[0], x[1], 1);
    }
}

inline void bfsSteps(const Graph& g, int s)
{
    int n = g.nodes();
    std::vector<int> dist((size_t)n, -1);
    adapt::DynamicArray<int> q;
    size_t head = 0;
    dist[(size_t)s] = 0;
    q.push_back(s);
    int step = 0;
    std::string order;
    while (head < q.size())
    {
        int u = q[head++];
        order += std::to_string(u) + " ";
        std::cout << "  step " << ++step << ": dequeue " << YEL << u << RST << " (distance " << dist[(size_t)u] << ")";
        std::string found;
        for (const auto& e : g.neighbors(u))
            if (dist[(size_t)e.to] == -1)
            {
                dist[(size_t)e.to] = dist[(size_t)u] + 1;
                q.push_back(e.to);
                found += std::to_string(e.to) + " ";
            }
        std::cout << "  new neighbours: " << (found.empty() ? "none" : found) << "  queue now " << MAG << listStr(q, head) << RST << "\n";
    }
    good("BFS order: " + order);
    std::cout << "  hops from " << s << ":  ";
    for (int i = 0; i < n; ++i) std::cout << i << "=" << (dist[(size_t)i] < 0 ? "unreachable" : std::to_string(dist[(size_t)i])) << "  ";
    std::cout << "\n";
    note("BFS uses a QUEUE and finds the shortest path in number of edges (unweighted). Time O(V+E).");
}

inline void dfsSteps(const Graph& g, int s)
{
    std::vector<bool> vis((size_t)g.nodes(), false);
    adapt::DynamicArray<int> st;
    st.push_back(s);
    int step = 0;
    std::string order;
    while (!st.empty())
    {
        int u = st[st.size() - 1];
        st.pop_back();
        if (vis[(size_t)u])
        {
            std::cout << "  step " << ++step << ": pop " << u << " (already visited, skip)\n";
            continue;
        }
        vis[(size_t)u] = true;
        order += std::to_string(u) + " ";
        const auto& nb = g.neighbors(u);
        for (int i = (int)nb.size() - 1; i >= 0; --i) if (!vis[(size_t)nb[(size_t)i].to]) st.push_back(nb[(size_t)i].to);
        std::cout << "  step " << ++step << ": pop " << YEL << u << RST << " -> visit,  stack now " << MAG << listStr(st) << RST << " (top = right)\n";
    }
    good("DFS order: " + order);
    note("DFS uses a STACK: goes as deep as possible first, then backtracks. Time O(V+E).");
}

inline void dijkstraSteps(const Graph& g, int s, int t)
{
    int n = g.nodes();
    std::vector<long long> d((size_t)n, adapt::INF);
    std::vector<int> par((size_t)n, -1);
    std::vector<bool> done((size_t)n, false);
    d[(size_t)s] = 0;
    for (int round = 1; round <= n; ++round)
    {
        int u = -1;
        for (int i = 0; i < n; ++i) if (!done[(size_t)i] && d[(size_t)i] < adapt::INF && (u < 0 || d[(size_t)i] < d[(size_t)u])) u = i;
        if (u < 0) break;
        done[(size_t)u] = true;
        std::vector<int> upd;
        for (const auto& e : g.neighbors(u))
        {
            if (e.w < 0)
            {
                bad("Dijkstra cannot handle negative weights.");
                return;
            }
            if (!done[(size_t)e.to] && d[(size_t)u] + e.w < d[(size_t)e.to])
            {
                d[(size_t)e.to] = d[(size_t)u] + e.w;
                par[(size_t)e.to] = u;
                upd.push_back(e.to);
            }
        }
        std::cout << "\n  round " << round << ": pick the closest unfinished node " << GRN << u << RST << " (dist " << d[(size_t)u] << ")\n   ";
        for (int i = 0; i < n; ++i)
        {
            const char* c = done[(size_t)i] ? bg(2) : "";
            for (int x : upd) if (x == i) c = bg(1);
            std::string val = d[(size_t)i] >= adapt::INF ? "∞" : std::to_string(d[(size_t)i]);
            std::cout << DIM << i << ":" << RST << c << " " << val << " " << RST << " ";
        }
        std::cout << "\n   " << DIM << "green = finished, yellow = just improved" << RST << "\n";
    }
    if (d[(size_t)t] >= adapt::INF)
    {
        bad("Node " + std::to_string(t) + " is not reachable from " + std::to_string(s) + ".");
        return;
    }
    auto p = adapt::buildPath(par, s, t);
    std::string ps;
    for (size_t i = 0; i < p.size(); ++i) ps += (i ? " -> " : "") + std::to_string(p[i]);
    good("Shortest path " + std::to_string(s) + " to " + std::to_string(t) + ": " + ps + "   total cost = " + std::to_string(d[(size_t)t]));
    note("Dijkstra: always finalize the nearest node. Needs non-negative weights. O((V+E) log V) with a heap.");
}

inline void topoSteps(const Graph& g)
{
    if (!g.directed())
    {
        bad("Topological sort needs a DIRECTED graph.");
        return;
    }
    int n = g.nodes();
    std::vector<int> indeg((size_t)n, 0);
    for (int u = 0; u < n; ++u) for (const auto& e : g.neighbors(u)) ++indeg[(size_t)e.to];
    std::cout << "  in-degrees: ";
    for (int i = 0; i < n; ++i) std::cout << i << ":" << indeg[(size_t)i] << "  ";
    std::cout << "\n";
    auto r = adapt::topologicalSort(g);
    std::string s;
    for (int x : r.order) s += std::to_string(x) + " ";
    if (r.cyclic)
    {
        bad("Circular dependency detected! Only these could be ordered: " + s);
    }
    else good("Valid order (everything comes after what it depends on): " + s);
    note("Kahn's algorithm: repeatedly take a node with in-degree 0 (queue). O(V+E).");
}

inline void graphModule()
{
    Graph g(6, false);
    sample(g, 1);
    for (;;)
    {
        title("GRAPH");
        showGraph(g);
        int c = menu({"Back", "BFS (queue) step by step", "DFS (stack) step by step", "Dijkstra shortest path",
                      "Topological sort (directed graphs)", "Cycle detection + connected components",
                      "Load sample: weighted undirected (road map)", "Load sample: directed (course prerequisites)",
                      "Build my own graph", "Random graph"});
        if (c == 0) return;
        int n = g.nodes();
        if (c == 1) bfsSteps(g, (int)askInt("Start node", 0, n - 1)), pause();
        else if (c == 2) dfsSteps(g, (int)askInt("Start node", 0, n - 1)), pause();
        else if (c == 3)
        {
            int s = (int)askInt("From node", 0, n - 1), t = (int)askInt("To node", 0, n - 1);
            dijkstraSteps(g, s, t);
            pause();
        }
        else if (c == 4)
        {
            topoSteps(g);
            pause();
        }
        else if (c == 5)
        {
            good(std::string("Cycle: ") + (adapt::hasCycle(g) ? "YES, this graph has a cycle" : "no cycle"));
            auto comp = adapt::connectedComponents(g);
            int k = 0;
            for (int x : comp) k = std::max(k, x + 1);
            std::cout << "  (components are meaningful for undirected graphs)  components = " << k << " :  ";
            for (int i = 0; i < n; ++i) std::cout << i << "→C" << comp[(size_t)i] << "  ";
            std::cout << "\n";
            pause();
        }
        else if (c == 6) sample(g, 1);
        else if (c == 7) sample(g, 2);
        else if (c == 8)
        {
            int nn = (int)askInt("Number of nodes", 2, 20, 5);
            bool dir = askYes("Directed graph?", false);
            bool wt = askYes("Weighted edges?", true);
            g = Graph(nn, dir);
            int m = (int)askInt("Number of edges", 0, 60, nn);
            for (int i = 0; i < m; ++i)
            {
                std::cout << DIM << "  edge " << i + 1 << "/" << m << RST << "\n";
                int u = (int)askInt("  from", 0, nn - 1), v = (int)askInt("  to", 0, nn - 1);
                long long w = wt ? askInt("  weight", 0, 100000, 1) : 1;
                g.addEdge(u, v, w);
            }
        }
        else if (c == 9)
        {
            int nn = (int)askInt("Number of nodes", 2, 20, 7);
            int m = (int)askInt("Number of edges", 1, 60, nn + 2);
            bool dir = askYes("Directed graph?", false);
            g = Graph(nn, dir);
            for (int i = 0; i < m; ++i)
            {
                int u = randInt(0, nn - 1), v = randInt(0, nn - 1);
                if (u == v) continue;
                if (dir && u > v) std::swap(u, v);  // keep it acyclic for the topological demo
                g.addEdge(u, v, randInt(1, 20));
            }
        }
    }
}

}
