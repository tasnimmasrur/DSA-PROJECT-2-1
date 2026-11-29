
#pragma once
#include <algorithm>
#include <climits>
#include <stdexcept>
#include <utility>
#include <vector>
#include "linear_structures.hpp"
#include "trees.hpp"

namespace adapt
{

struct Edge
{
    int to;
    long long w;
};

class Graph
{
    int n_;
    bool directed_;
    std::vector<std::vector<Edge>> adj_;
    void check(int u) const
    {
        if (u < 0 || u >= n_) throw std::out_of_range("Graph: bad node");
    }

public:
    explicit Graph(int n = 0, bool directed = false) : n_(n), directed_(directed), adj_(n) {}
    int nodes() const
    {
        return n_;
    }
    bool directed() const
    {
        return directed_;
    }
    int addNode()
    {
        adj_.emplace_back();
        return n_++;
    }
    void addEdge(int u, int v, long long w = 1)
    {
        check(u);
        check(v);
        adj_[u].push_back({v, w});
        if (!directed_) adj_[v].push_back({u, w});
    }
    void removeEdge(int u, int v)
    {
        check(u);
        check(v);
        auto rm = [](std::vector<Edge>& e, int t)
        {
            e.erase(std::remove_if(e.begin(), e.end(), [t](const Edge& x)
            {
                return x.to == t;
            }), e.end());
        };
        rm(adj_[u], v);
        if (!directed_) rm(adj_[v], u);
    }
    const std::vector<Edge>& neighbors(int u) const
    {
        check(u);
        return adj_[u];
    }
};


struct BfsResult
{
    std::vector<int> order;
    std::vector<int> dist;
    std::vector<int> parent;
};

inline BfsResult bfs(const Graph& g, int src)
{
    BfsResult r;
    r.dist.assign(g.nodes(), -1);
    r.parent.assign(g.nodes(), -1);
    Queue<int> q;
    r.dist[src] = 0;
    q.enqueue(src);
    while (!q.empty())
    {
        int u = q.dequeue();
        r.order.push_back(u);
        for (const Edge& e : g.neighbors(u))
        {
            if (r.dist[e.to] == -1)
            {
                r.dist[e.to] = r.dist[u] + 1;
                r.parent[e.to] = u;
                q.enqueue(e.to);
            }
        }
    }
    return r;
}


inline std::vector<int> dfs(const Graph& g, int src)
{
    std::vector<int> order;
    std::vector<bool> vis(g.nodes(), false);
    Stack<int> st;
    st.push(src);
    while (!st.empty())
    {
        int u = st.pop();
        if (vis[u]) continue;
        vis[u] = true;
        order.push_back(u);
        const auto& nb = g.neighbors(u);
        for (int i = (int)nb.size() - 1; i >= 0; --i)
            if (!vis[nb[i].to]) st.push(nb[i].to);
    }
    return order;
}

inline std::vector<int> connectedComponents(const Graph& g)
{
    std::vector<int> comp(g.nodes(), -1);
    int c = 0;
    for (int s = 0; s < g.nodes(); ++s)
    {
        if (comp[s] != -1) continue;
        for (int v : dfs(g, s)) comp[v] = c;
        ++c;
    }
    return comp;
}

namespace detail
{
inline bool cycleDirected(const Graph& g, int u, std::vector<int>& color)
{
    color[u] = 1;  // visiting
    for (const Edge& e : g.neighbors(u))
    {
        if (color[e.to] == 1) return true;
        if (color[e.to] == 0 && cycleDirected(g, e.to, color)) return true;
    }
    color[u] = 2;
    return false;
}
inline bool cycleUndirected(const Graph& g, int u, int parent, std::vector<bool>& vis)
{
    vis[u] = true;
    bool skippedParent = false;
    for (const Edge& e : g.neighbors(u))
    {
        if (e.to == parent && !skippedParent)
        {
            skippedParent = true;
            continue;
        }
        if (vis[e.to]) return true;
        if (cycleUndirected(g, e.to, u, vis)) return true;
    }
    return false;
}
}

inline bool hasCycle(const Graph& g)
{
    if (g.directed())
    {
        std::vector<int> color(g.nodes(), 0);
        for (int i = 0; i < g.nodes(); ++i)
            if (color[i] == 0 && detail::cycleDirected(g, i, color)) return true;
        return false;
    }
    std::vector<bool> vis(g.nodes(), false);
    for (int i = 0; i < g.nodes(); ++i)
        if (!vis[i] && detail::cycleUndirected(g, i, -1, vis)) return true;
    return false;
}


struct PathResult
{
    std::vector<long long> dist;
    std::vector<int> parent;
};
constexpr long long INF = LLONG_MAX / 4;

inline PathResult dijkstra(const Graph& g, int src)
{
    PathResult r;
    r.dist.assign(g.nodes(), INF);
    r.parent.assign(g.nodes(), -1);
    MinHeap<std::pair<long long, int>> pq;
    r.dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty())
    {
        auto [d, u] = pq.pop();
        if (d > r.dist[u]) continue;
        for (const Edge& e : g.neighbors(u))
        {
            if (e.w < 0) throw std::runtime_error("Dijkstra: negative edge weight");
            if (d + e.w < r.dist[e.to])
            {
                r.dist[e.to] = d + e.w;
                r.parent[e.to] = u;
                pq.push({r.dist[e.to], e.to});
            }
        }
    }
    return r;
}

inline std::vector<int> buildPath(const std::vector<int>& parent, int src, int dst)
{
    std::vector<int> p;
    for (int v = dst; v != -1; v = parent[v]) p.push_back(v);
    std::reverse(p.begin(), p.end());
    if (p.empty() || p.front() != src) return {};
    return p;
}


struct TopoResult
{
    std::vector<int> order;
    bool cyclic = false;
};

inline TopoResult topologicalSort(const Graph& g)
{
    TopoResult r;
    std::vector<int> indeg(g.nodes(), 0);
    for (int u = 0; u < g.nodes(); ++u)
        for (const Edge& e : g.neighbors(u)) ++indeg[e.to];
    Queue<int> q;
    for (int i = 0; i < g.nodes(); ++i) if (indeg[i] == 0) q.enqueue(i);
    while (!q.empty())
    {
        int u = q.dequeue();
        r.order.push_back(u);
        for (const Edge& e : g.neighbors(u))
            if (--indeg[e.to] == 0) q.enqueue(e.to);
    }
    r.cyclic = (int)r.order.size() != g.nodes();
    return r;
}


struct SearchResult
{
    long long index;
    long long comparisons;
};

inline SearchResult linearSearch(const std::vector<int>& a, int key)
{
    long long cmp = 0;
    for (std::size_t i = 0; i < a.size(); ++i)
    {
        ++cmp;
        if (a[i] == key) return {(long long)i, cmp};
    }
    return {-1, cmp};
}


inline SearchResult binarySearch(const std::vector<int>& a, int key)
{
    long long cmp = 0;
    long long lo = 0, hi = (long long)a.size() - 1;
    while (lo <= hi)
    {
        long long mid = lo + (hi - lo) / 2;
        ++cmp;
        if (a[mid] == key) return {mid, cmp};
        if (a[mid] < key) lo = mid + 1;
        else hi = mid - 1;
    }
    return {-1, cmp};
}

}
