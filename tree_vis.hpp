#pragma once
#include <cmath>
#include <functional>
#include <string>
#include <vector>
#include "linear_structures.hpp"
#include "ui.hpp"

namespace treevis
{
using namespace ui;
using adapt::DynamicArray;


struct TNode
{
    int key;
    int l = -1, r = -1;
    int col = 0;
};

inline void drawTree(const std::vector<TNode>& t, int root)
{
    if (root < 0 || t.empty())
    {
        note("(empty tree)");
        return;
    }
    int maxLen = 1;
    for (auto& x : t) maxLen = std::max(maxLen, len(x.key));
    int cw = maxLen + 3;
    std::vector<int> pos(t.size(), -1), dep(t.size(), 0);
    int counter = 0, maxd = 0;
    std::function<void(int, int)> go = [&](int u, int d)
    {
        if (u < 0) return;
        go(t[(size_t)u].l, d + 1);
        pos[(size_t)u] = counter++;
        dep[(size_t)u] = d;
        maxd = std::max(maxd, d);
        go(t[(size_t)u].r, d + 1);
    };
    go(root, 0);
    int W = counter * cw;
    if (W > 118)
    {
        note("(tree is wide -> sideways view: root on the left, right child above, left child below)");
        std::function<void(int, int)> side = [&](int u, int d)
        {
            if (u < 0) return;
            side(t[(size_t)u].r, d + 1);
            std::cout << "  " << std::string((size_t)d * 5, ' ') << nodeStyle(t[(size_t)u].col) << "(" << t[(size_t)u].key << ")" << RST << "\n";
            side(t[(size_t)u].l, d + 1);
        };
        side(root, 0);
        return;
    }
    int rows = 2 * maxd + 1;
    std::vector<std::vector<std::string>> g((size_t)rows, std::vector<std::string>((size_t)W, " "));
    auto center = [&](int u)
    {
        return pos[(size_t)u] * cw + cw / 2;
    };
    for (size_t u = 0; u < t.size(); ++u)
    {
        if (pos[u] < 0) continue;
        std::string lab = "(" + std::to_string(t[u].key) + ")";
        int c = center((int)u), st = c - (int)lab.size() / 2;
        for (size_t k = 0; k < lab.size(); ++k)
            g[(size_t)(2 * dep[u])][(size_t)(st + (int)k)] = std::string(nodeStyle(t[u].col)) + lab[k] + RST;
        int lc = t[u].l >= 0 ? center(t[u].l) : -1, rc = t[u].r >= 0 ? center(t[u].r) : -1;
        size_t row = (size_t)(2 * dep[u] + 1);
        auto put = [&](int x, const char* s)
        {
            g[row][(size_t)x] = std::string(DIM) + s + RST;
        };
        if (lc >= 0 && rc >= 0)
        {
            put(lc, "┌");
            for (int x = lc + 1; x < c; ++x) put(x, "─");
            put(c, "┴");
            for (int x = c + 1; x < rc; ++x) put(x, "─");
            put(rc, "┐");
        }
        else if (lc >= 0)
        {
            put(lc, "┌");
            for (int x = lc + 1; x < c; ++x) put(x, "─");
            put(c, "┘");
        }
        else if (rc >= 0)
        {
            put(c, "└");
            for (int x = c + 1; x < rc; ++x) put(x, "─");
            put(rc, "┐");
        }
    }
    for (auto& row : g)
    {
        size_t last = row.size();
        while (last > 0 && row[last - 1] == " ") --last;
        std::cout << "  ";
        for (size_t i = 0; i < last; ++i) std::cout << row[i];
        std::cout << "\n";
    }
}

inline void colorKeys(std::vector<TNode>& t, const std::vector<int>& keys, int col)
{
    for (int k : keys) for (auto& x : t) if (x.key == k) x.col = col;
}


inline std::vector<TNode> arrTree(const DynamicArray<int>& a, const std::vector<int>& col)
{
    std::vector<TNode> t(a.size());
    for (size_t i = 0; i < a.size(); ++i)
    {
        t[i].key = a[i];
        t[i].l = 2 * i + 1 < a.size() ? (int)(2 * i + 1) : -1;
        t[i].r = 2 * i + 2 < a.size() ? (int)(2 * i + 2) : -1;
        t[i].col = i < col.size() ? col[i] : 0;
    }
    return t;
}
inline std::vector<int> vecOf(const DynamicArray<int>& a)
{
    std::vector<int> v(a.size());
    for (size_t i = 0; i < a.size(); ++i) v[i] = a[i];
    return v;
}
inline void printSeq(const char* name, const std::vector<int>& v)
{
    std::cout << "  " << CYN << name << RST << ": ";
    for (size_t i = 0; i < v.size(); ++i)
    {
        if (i >= 30)
        {
            std::cout << "... (" << v.size() << " items)";
            break;
        }
        std::cout << v[i] << (i + 1 < v.size() ? " " : "");
    }
    std::cout << "\n";
}


class VBST
{
public:
    struct Node
    {
        int key;
        Node *l, *r;
    };
    Node* root = nullptr;
    size_t n = 0;
    VBST() = default;
    VBST(const VBST&) = delete;
    VBST& operator=(const VBST&) = delete;
    ~VBST()
    {
        clear();
    }
    void clear()
    {
        std::vector<Node*> st;
        if (root) st.push_back(root);
        while (!st.empty())
        {
            Node* x = st.back();
            st.pop_back();
            if (x->l) st.push_back(x->l);
            if (x->r) st.push_back(x->r);
            delete x;
        }
        root = nullptr;
        n = 0;
    }
    bool insert(int k, std::vector<int>* path = nullptr, long long* cmp = nullptr)
    {
        if (!root)
        {
            root = new Node{k, nullptr, nullptr};
            ++n;
            return true;
        }
        Node* c = root;
        for (;;)
        {
            if (path) path->push_back(c->key);
            if (cmp) ++*cmp;
            if (k < c->key)
            {
                if (!c->l)
                {
                    c->l = new Node{k, nullptr, nullptr};
                    ++n;
                    return true;
                }
                c = c->l;
            }
            else if (c->key < k)
            {
                if (!c->r)
                {
                    c->r = new Node{k, nullptr, nullptr};
                    ++n;
                    return true;
                }
                c = c->r;
            }
            else return false;
        }
    }
    bool find(int k, std::vector<int>* path = nullptr, long long* cmp = nullptr) const
    {
        Node* c = root;
        while (c)
        {
            if (path) path->push_back(c->key);
            if (cmp) ++*cmp;
            if (k < c->key) c = c->l;
            else if (c->key < k) c = c->r;
            else return true;
        }
        return false;
    }
    bool erase(int k, std::vector<int>* path = nullptr)
    {
        Node *p = nullptr, *c = root;
        while (c && c->key != k)
        {
            if (path) path->push_back(c->key);
            p = c;
            c = k < c->key ? c->l : c->r;
        }
        if (!c) return false;
        if (path) path->push_back(c->key);
        if (c->l && c->r)
        {
            Node *sp = c, *s = c->r;
            while (s->l)
            {
                sp = s;
                s = s->l;
            }
            c->key = s->key;
            (sp == c ? sp->r : sp->l) = s->r;
            delete s;
        }
        else
        {
            Node* ch = c->l ? c->l : c->r;
            if (!p) root = ch;
            else (p->l == c ? p->l : p->r) = ch;
            delete c;
        }
        --n;
        return true;
    }
    int height() const
    {
        if (!root) return 0;
        std::vector<Node*> cur{root};
        int h = 0;
        while (!cur.empty())
        {
            ++h;
            std::vector<Node*> nx;
            for (Node* x : cur)
            {
                if (x->l) nx.push_back(x->l);
                if (x->r) nx.push_back(x->r);
            }
            cur.swap(nx);
        }
        return h;
    }
    long long rangeCount(int lo, int hi) const
    {
        long long c = 0;
        std::vector<Node*> st;
        if (root) st.push_back(root);
        while (!st.empty())
        {
            Node* x = st.back();
            st.pop_back();
            if (x->key >= lo && x->key <= hi) ++c;
            if (lo < x->key && x->l) st.push_back(x->l);
            if (x->key < hi && x->r) st.push_back(x->r);
        }
        return c;
    }
    std::vector<int> inorder() const
    {
        std::vector<int> r;
        std::vector<Node*> st;
        Node* c = root;
        while (c || !st.empty())
        {
            while (c)
            {
                st.push_back(c);
                c = c->l;
            }
            c = st.back();
            st.pop_back();
            r.push_back(c->key);
            c = c->r;
        }
        return r;
    }
    std::vector<int> preorder() const
    {
        std::vector<int> r;
        std::vector<Node*> st;
        if (root) st.push_back(root);
        while (!st.empty())
        {
            Node* x = st.back();
            st.pop_back();
            r.push_back(x->key);
            if (x->r) st.push_back(x->r);
            if (x->l) st.push_back(x->l);
        }
        return r;
    }
    std::vector<int> postorder() const
    {
        std::vector<int> r;
        std::vector<Node*> st;
        if (root) st.push_back(root);
        while (!st.empty())
        {
            Node* x = st.back();
            st.pop_back();
            r.push_back(x->key);
            if (x->l) st.push_back(x->l);
            if (x->r) st.push_back(x->r);
        }
        std::reverse(r.begin(), r.end());
        return r;
    }
    std::vector<int> levelorder() const
    {
        std::vector<int> r;
        std::vector<Node*> q;
        if (root) q.push_back(root);
        for (size_t i = 0; i < q.size(); ++i)
        {
            r.push_back(q[i]->key);
            if (q[i]->l) q.push_back(q[i]->l);
            if (q[i]->r) q.push_back(q[i]->r);
        }
        return r;
    }
    int minKey() const
    {
        Node* c = root;
        while (c->l) c = c->l;
        return c->key;
    }
    int maxKey() const
    {
        Node* c = root;
        while (c->r) c = c->r;
        return c->key;
    }
    std::vector<TNode> snapshot() const
    {
        std::vector<TNode> t;
        if (!root) return t;
        std::vector<std::pair<Node*, int>> st;
        t.push_back(TNode{root->key});
        st.push_back({root, 0});
        while (!st.empty())
        {
            auto [x, id] = st.back();
            st.pop_back();
            if (x->l)
            {
                t.push_back(TNode{x->l->key});
                int c = (int)t.size() - 1;
                t[(size_t)id].l = c;
                st.push_back({x->l, c});
            }
            if (x->r)
            {
                t.push_back(TNode{x->r->key});
                int c = (int)t.size() - 1;
                t[(size_t)id].r = c;
                st.push_back({x->r, c});
            }
        }
        return t;
    }
};

inline void showBST(const VBST& b, const std::vector<int>& yellow = {}, const std::vector<int>& green = {},
                    const std::vector<int>& red = {})
{
    int h = b.height();
    int ideal = b.n ? (int)std::ceil(std::log2((double)b.n + 1)) : 0;
    std::cout << "\n  " << BOLD << "Binary Search Tree" << RST << "   nodes = " << b.n << "   height = " << h
              << "   (best possible height = " << ideal << ")\n";
    if (b.n > 70)
    {
        note("Too many nodes to draw (showing only numbers).");
        if (h > 3 * ideal) warn("height is much bigger than log2(n): the tree is skewed -> operations become O(n)!");
        return;
    }
    auto t = b.snapshot();
    colorKeys(t, yellow, 1);
    colorKeys(t, green, 2);
    colorKeys(t, red, 3);
    drawTree(t, t.empty() ? -1 : 0);
    if (b.n > 3 && h >= (int)b.n - 1) warn("This tree is a straight chain (height = n): search is O(n), same as a linked list!");
    else if (h > 2 * ideal && b.n > 7) warn("The tree is unbalanced (tall). A balanced tree would have height " + std::to_string(ideal) + ".");
}

inline void bstModule()
{
    VBST b;
    for (int x :
            {
                11, 2, 29, 1, 7, 15, 40, 35
            }) b.insert(x);
    std::vector<int> y, g, r;
    for (;;)
    {
        title("BINARY SEARCH TREE   (left < node < right)");
        showBST(b, y, g, r);
        y.clear();
        g.clear();
        r.clear();
        int c = menu({"Back", "Insert", "Insert many numbers", "Search (show path)", "Delete", "Min / Max",
                      "Traversals (inorder, preorder, postorder, level)", "Range count [lo, hi]",
                      "Fill random (n)", "Fill SORTED 1..n  (watch the tree become a chain!)", "Clear"});
        if (c == 0) return;
        if (c == 1)
        {
            int k = (int)askInt("Key", -9999, 99999);
            std::vector<int> p;
            if (b.insert(k, &p))
            {
                y = p;
                g = {k};
                good("Inserted: walked down the path (yellow) and attached as a new leaf (green).");
            }
            else
            {
                y = p;
                bad("Duplicate keys are not allowed.");
            }
        }
        else if (c == 2)
        {
            auto v = askList("Keys", -9999, 99999, 100000);
            for (int k : v) b.insert(k);
            good("Inserted " + std::to_string(v.size()) + " numbers (duplicates skipped).");
        }
        else if (c == 3)
        {
            int k = (int)askInt("Search key", -9999, 99999);
            std::vector<int> p;
            long long cmp = 0;
            bool f = b.find(k, &p, &cmp);
            y = p;
            if (f) g = {k};
            showBST(b, y, g);
            if (f) good("Found after " + std::to_string(cmp) + " comparisons (path in yellow).");
            else bad("Not found after " + std::to_string(cmp) + " comparisons.");
            pause();
        }
        else if (c == 4)
        {
            if (!b.n)
            {
                bad("Tree is empty.");
                continue;
            }
            int k = (int)askInt("Key to delete", -9999, 99999);
            std::vector<int> p;
            if (!b.find(k))
            {
                bad("Key not found.");
                continue;
            }
            std::cout << "\n  Before deleting (node to delete in red):\n";
            showBST(b, {}, {}, {k});
            b.erase(k, &p);
            good("Deleted. (leaf: just remove | one child: child takes its place | two children: replaced by inorder successor)");
        }
        else if (c == 5)
        {
            if (!b.n) bad("Tree is empty.");
            else
            {
                g = {b.minKey(), b.maxKey()};
                good("min = " + std::to_string(b.minKey()) + " (go left always),  max = " + std::to_string(b.maxKey()) + " (go right always)");
            }
        }
        else if (c == 6)
        {
            if (!b.n)
            {
                bad("Tree is empty.");
                continue;
            }
            std::cout << "\n";
            printSeq("Inorder   (L, node, R)  -> sorted!", b.inorder());
            printSeq("Preorder  (node, L, R)", b.preorder());
            printSeq("Postorder (L, R, node)", b.postorder());
            printSeq("Level order (BFS)     ", b.levelorder());
            pause();
        }
        else if (c == 7)
        {
            int lo = (int)askInt("lo", -9999, 99999), hi = (int)askInt("hi", -9999, 99999);
            good("keys in [" + std::to_string(lo) + ", " + std::to_string(hi) + "] = " + std::to_string(b.rangeCount(lo, hi)));
            if (b.n <= 70) for (int k : b.inorder()) if (k >= lo && k <= hi) g.push_back(k);
        }
        else if (c == 8)
        {
            int n = (int)askInt("How many keys", 1, 100000, 12);
            b.clear();
            int mx = std::max(99, n * 5);
            for (int i = 0; i < n; ++i) b.insert(randInt(0, mx));
        }
        else if (c == 9)
        {
            int n = (int)askInt("How many keys", 1, 20000, 10);
            b.clear();
            for (int i = 1; i <= n; ++i) b.insert(i);
        }
        else if (c == 10) b.clear();
    }
}

inline void btreeRec(const DynamicArray<int>& a, size_t i, int mode, std::vector<int>& out)
{
    if (i >= a.size()) return;
    if (mode == 1) out.push_back(a[i]);
    btreeRec(a, 2 * i + 1, mode, out);
    if (mode == 0) out.push_back(a[i]);
    btreeRec(a, 2 * i + 2, mode, out);
    if (mode == 2) out.push_back(a[i]);
}
inline void binaryTreeModule()
{
    DynamicArray<int> a;
    for (int x :
            {
                1, 2, 3, 4, 5, 6, 7
            }) a.push_back(x);
    std::vector<int> col;
    for (;;)
    {
        title("BINARY TREE  (complete tree, filled level by level)");
        std::cout << "\n  nodes = " << a.size() << "\n";
        if (a.size() > 40) note("Too many nodes to draw.");
        else
        {
            auto t = arrTree(a, col);
            drawTree(t, a.empty() ? -1 : 0);
        }
        col.clear();
        if (!a.empty() && a.size() <= 30) note("array form: index i -> children 2i+1 and 2i+2, parent (i-1)/2");
        int c = menu({"Back", "Insert (next free place, level order)", "Delete a value (last node takes its place)",
                      "Search (level order)", "Traversals", "Fill random", "Clear"});
        if (c == 0) return;
        if (c == 1)
        {
            a.push_back((int)askInt("Value", -9999, 99999));
            col.assign(a.size(), 0);
            col[a.size() - 1] = 2;
        }
        else if (c == 2)
        {
            long long i = a.indexOf((int)askInt("Value", -9999, 99999));
            if (i < 0)
            {
                bad("Not found.");
                continue;
            }
            a[(size_t)i] = a[a.size() - 1];
            a.pop_back();
            good("Deleted: the last node moved into the hole, so the tree stays complete.");
        }
        else if (c == 3)
        {
            int k = (int)askInt("Value", -9999, 99999);
            col.assign(a.size(), 0);
            size_t i = 0;
            for (; i < a.size(); ++i)
            {
                col[i] = 1;
                if (a[i] == k)
                {
                    col[i] = 2;
                    break;
                }
            }
            if (i < a.size()) good("Found at index " + std::to_string(i) + " after " + std::to_string(i + 1) + " checks. A plain binary tree has no order, so search is O(n).");
            else bad("Not found (had to check every node: O(n)).");
        }
        else if (c == 4)
        {
            std::vector<int> r;
            btreeRec(a, 0, 0, r);
            printSeq("Inorder    ", r);
            r.clear();
            btreeRec(a, 0, 1, r);
            printSeq("Preorder   ", r);
            r.clear();
            btreeRec(a, 0, 2, r);
            printSeq("Postorder  ", r);
            printSeq("Level order", vecOf(a));
            pause();
        }
        else if (c == 5)
        {
            int n = (int)askInt("How many", 1, 40, 9);
            a.clear();
            for (int i = 0; i < n; ++i) a.push_back(randInt(1, 99));
        }
        else if (c == 6) a.clear();
    }
}


class VHeap
{
public:
    DynamicArray<int> a;
    bool minHeap;
    explicit VHeap(bool m) : minHeap(m) {}
    bool better(int x, int y) const
    {
        return minHeap ? x < y : x > y;
    }
    void insert(int v, std::vector<int>& path)
    {
        a.push_back(v);
        size_t i = a.size() - 1;
        path.push_back((int)i);
        while (i > 0)
        {
            size_t p = (i - 1) / 2;
            if (better(a[i], a[p]))
            {
                std::swap(a[i], a[p]);
                i = p;
                path.push_back((int)i);
            }
            else break;
        }
    }
    int extract(std::vector<int>& path)
    {
        int top = a[0];
        a[0] = a[a.size() - 1];
        a.pop_back();
        size_t i = 0, n = a.size();
        path.push_back(0);
        while (n)
        {
            size_t l = 2 * i + 1, r = l + 1, m = i;
            if (l < n && better(a[l], a[m])) m = l;
            if (r < n && better(a[r], a[m])) m = r;
            if (m == i) break;
            std::swap(a[i], a[m]);
            i = m;
            path.push_back((int)i);
        }
        return top;
    }
    void heapify(const std::vector<int>& v)
    {
        a.clear();
        for (int x : v) a.push_back(x);
        for (long long s = (long long)a.size() / 2 - 1; s >= 0; --s)
        {
            size_t i = (size_t)s, n = a.size();
            for (;;)
            {
                size_t l = 2 * i + 1, r = l + 1, m = i;
                if (l < n && better(a[l], a[m])) m = l;
                if (r < n && better(a[r], a[m])) m = r;
                if (m == i) break;
                std::swap(a[i], a[m]);
                i = m;
            }
        }
    }
};

inline void heapModule()
{
    int t = menu({"Back", "Min-Heap  (smallest on top)", "Max-Heap  (largest on top)"}, "Type");
    if (t == 0) return;
    VHeap h(t == 1);
    h.heapify({20, 5, 15, 3, 9, 8, 1});
    std::vector<int> col;
    std::string last;
    for (;;)
    {
        title(h.minHeap ? "MIN-HEAP  (priority queue)" : "MAX-HEAP  (priority queue)");
        std::cout << "\n  size = " << h.a.size() << (h.a.empty() ? "" : "   top = ") << (h.a.empty() ? "" : std::to_string(h.a[0])) << "\n";
        if (h.a.size() > 40) note("Too many nodes to draw.");
        else
        {
            auto tr = arrTree(h.a, col);
            drawTree(tr, h.a.empty() ? -1 : 0);
            if (!h.a.empty())
            {
                std::cout << "\n";
                std::vector<int> v = vecOf(h.a), cc(v.size(), 0);
                for (size_t i = 0; i < cc.size() && i < col.size(); ++i) cc[i] = col[i];
                drawCells(v, cc);
            }
        }
        if (!last.empty()) std::cout << "  " << RED << last << RST << "\n";
        last.clear();
        col.clear();
        int c = menu({"Back", "Insert (sift up)", "Extract top (sift down)", "Peek", "Build heap from my numbers (heapify)",
                      "Heap sort demo (extract everything)", "Fill random", "Clear"});
        if (c == 0) return;
        if (c == 1)
        {
            std::vector<int> p;
            h.insert((int)askInt("Value", -9999, 99999), p);
            col.assign(h.a.size(), 0);
            for (int i : p) col[(size_t)i] = 1;
            col[(size_t)p.back()] = 2;
            good("Added at the end, then swapped upward (yellow path) until the heap rule holds: O(log n).");
        }
        else if (c == 2)
        {
            if (h.a.empty())
            {
                bad("Heap is empty.");
                continue;
            }
            std::vector<int> p;
            int v = h.extract(p);
            last = "extracted: " + std::to_string(v);
            col.assign(h.a.size(), 0);
            for (int i : p) if ((size_t)i < col.size()) col[(size_t)i] = 1;
            if (!p.empty() && (size_t)p.back() < col.size()) col[(size_t)p.back()] = 2;
        }
        else if (c == 3)
        {
            if (h.a.empty()) bad("Heap is empty.");
            else
            {
                col.assign(h.a.size(), 0);
                col[0] = 2;
                good("top = " + std::to_string(h.a[0]) + "  (O(1))");
            }
        }
        else if (c == 4)
        {
            h.heapify(askList("Numbers", -9999, 99999, 1000));
            good("Heap built bottom-up in O(n).");
        }
        else if (c == 5)
        {
            VHeap cp(h.minHeap);
            cp.a = h.a;
            std::vector<int> out, p;
            while (!cp.a.empty())
            {
                p.clear();
                out.push_back(cp.extract(p));
            }
            printSeq(h.minHeap ? "Heap sort (ascending) " : "Heap sort (descending)", out);
            note("Extracting everything gives sorted order: n times O(log n) = O(n log n).");
            pause();
        }
        else if (c == 6)
        {
            int n = (int)askInt("How many", 1, 40, 10);
            VHeap tmp(h.minHeap);
            std::vector<int> v;
            for (int i = 0; i < n; ++i) v.push_back(randInt(1, 99));
            h.heapify(v);
        }
        else if (c == 7) h.a.clear();
    }
}

class VHash
{
public:
    struct Node
    {
        int key;
        Node* next;
    };
    std::vector<Node*> b;
    size_t n = 0;
    long long rehashes = 0;
    explicit VHash(size_t m = 7) : b(m, nullptr) {}
    VHash(const VHash&) = delete;
    VHash& operator=(const VHash&) = delete;
    ~VHash()
    {
        clear();
    }
    size_t idx(int k) const
    {
        long long m = (long long)b.size();
        return (size_t)(((long long)k % m + m) % m);
    }
    void clear()
    {
        for (auto& h : b)
        {
            while (h)
            {
                Node* t = h;
                h = h->next;
                delete t;
            }
        }
        n = 0;
    }
    bool find(int k, long long* cmp = nullptr) const
    {
        for (Node* c = b[idx(k)]; c; c = c->next)
        {
            if (cmp) ++*cmp;
            if (c->key == k) return true;
        }
        return false;
    }
    void rehash(size_t m)
    {
        std::vector<Node*> nb(m, nullptr);
        std::vector<Node*> old;
        old.swap(b);
        b.swap(nb);
        for (Node* h : old) while (h)
            {
                Node* nx = h->next;
                size_t i = idx(h->key);
                h->next = b[i];
                b[i] = h;
                h = nx;
            }
        ++rehashes;
    }

    int insert(int k)
    {
        if (find(k)) return 0;
        int r = 1;
        if ((double)(n + 1) / (double)b.size() > 0.75)
        {
            rehash(b.size() * 2 + 1);
            r = 2;
        }
        size_t i = idx(k);
        b[i] = new Node{k, b[i]};
        ++n;
        return r;
    }
    bool erase(int k)
    {
        Node **pp = &b[idx(k)];
        while (*pp && (*pp)->key != k) pp = &(*pp)->next;
        if (!*pp) return false;
        Node* t = *pp;
        *pp = t->next;
        delete t;
        --n;
        return true;
    }
    size_t chainLen(size_t i) const
    {
        size_t c = 0;
        for (Node* x = b[i]; x; x = x->next) ++c;
        return c;
    }
};

inline void showHash(const VHash& h, int hiBucket = -1, int hiKey = INT_MIN, int hiCol = 2)
{
    size_t longest = 0, empty = 0;
    long long coll = 0;
    for (size_t i = 0; i < h.b.size(); ++i)
    {
        size_t c = h.chainLen(i);
        longest = std::max(longest, c);
        if (!c) ++empty;
        if (c > 1) coll += (long long)c - 1;
    }
    std::printf("\n  %sHash Table%s (separate chaining)   buckets m = %zu   items n = %zu   load factor = %.2f\n", BOLD, RST,
                h.b.size(), h.n, (double)h.n / (double)h.b.size());
    std::printf("  hash function: h(key) = key mod %zu     longest chain = %zu   empty buckets = %zu   collisions = %lld   rehashes = %lld\n",
                h.b.size(), longest, empty, coll, h.rehashes);
    if (h.b.size() > 40)
    {
        note("Too many buckets to draw.");
        return;
    }
    for (size_t i = 0; i < h.b.size(); ++i)
    {
        std::cout << "  " << DIM << "[" << (i < 10 && h.b.size() > 10 ? " " : "") << i << "]" << RST << " ";
        size_t cl = h.chainLen(i);
        if (!cl)
        {
            std::cout << DIM << "∅" << RST << "\n";
            continue;
        }
        size_t pos = 0;
        for (VHash::Node* c = h.b[i]; c; c = c->next, ++pos)
        {
            bool hl = (int)i == hiBucket && c->key == hiKey;
            const char* st = hl ? bg(hiCol) : (cl > 1 ? bg(3) : bg(0));
            std::cout << st << " " << c->key << " " << RST << (c->next ? " ─▶ " : " ─▶ ");
        }
        std::cout << DIM << "∅" << RST;
        if (cl > 1) std::cout << RED << "   <- collision chain (" << cl << ")" << RST;
        std::cout << "\n";
    }
}

inline void hashModule()
{
    VHash h(7);
    for (int x :
            {
                10, 17, 3, 8, 12
            }) h.insert(x);  // 10,17,3 collide in bucket 3
    int hb = -1, hk = INT_MIN, hc = 2;
    for (;;)
    {
        title("HASH TABLE");
        showHash(h, hb, hk, hc);
        hb = -1;
        hk = INT_MIN;
        int c = menu({"Back", "Insert", "Search", "Delete", "Insert many numbers", "Fill random (big data OK)",
                      "Start over with a table size", "Clear"});
        if (c == 0) return;
        if (c == 1)
        {
            int k = (int)askInt("Key", -99999, 999999);
            size_t i = h.idx(k);
            size_t before = h.chainLen(i);
            int r = h.insert(k);
            if (r == 0) bad("Key already exists.");
            else
            {
                if (r == 2) warn("Load factor passed 0.75 -> table grew and every key was re-hashed (rehash).");
                hb = (int)h.idx(k);
                hk = k;
                hc = 2;
                if (before > 0 && r == 1) warn("Collision! bucket " + std::to_string(i) + " already had " + std::to_string(before) + " key(s); new key joins the chain.");
                else good("Inserted into bucket " + std::to_string(h.idx(k)) + ": O(1) average.");
            }
        }
        else if (c == 2)
        {
            int k = (int)askInt("Key", -99999, 999999);
            long long cmp = 0;
            bool f = h.find(k, &cmp);
            hb = (int)h.idx(k);
            hk = k;
            hc = f ? 2 : 1;
            std::cout << "  h(" << k << ") = " << h.idx(k) << "  -> jump straight to bucket " << h.idx(k) << ", compare " << cmp << " key(s)\n";
            if (f) good("Found.");
            else bad("Not found.");
        }
        else if (c == 3)
        {
            int k = (int)askInt("Key", -99999, 999999);
            if (h.erase(k)) good("Deleted.");
            else bad("Key not found.");
        }
        else if (c == 4)
        {
            for (int k : askList("Keys", -99999, 999999, 1000000)) h.insert(k);
        }
        else if (c == 5)
        {
            int n = (int)askInt("How many keys", 1, 1000000, 20);
            for (int i = 0; i < n; ++i) h.insert(randInt(0, n * 20));
        }
        else if (c == 6)
        {
            size_t m = (size_t)askInt("Number of buckets", 1, 1000, 7);
            h.clear();
            h.b.assign(m, nullptr);
            h.rehashes = 0;
        }
        else if (c == 7) h.clear();
    }
}

}
