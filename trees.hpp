
#pragma once
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <utility>
#include "linear_structures.hpp"

namespace adapt
{


template <typename K>
class BST
{
    struct Node
    {
        K key;
        Node *l, *r;
        explicit Node(const K& k) : key(k), l(nullptr), r(nullptr) {}
    };
    Node* root_;
    std::size_t size_;
    mutable long long cmp_;

    static void destroy(Node* n)
    {
        if (!n) return;
        destroy(n->l);
        destroy(n->r);
        delete n;
    }
    static Node* minNode(Node* n)
    {
        while (n->l) n = n->l;
        return n;
    }
    static Node* maxNode(Node* n)
    {
        while (n->r) n = n->r;
        return n;
    }

    static Node* eraseRec(Node* n, const K& k, bool& removed)
    {
        if (!n) return nullptr;
        if (k < n->key) n->l = eraseRec(n->l, k, removed);
        else if (n->key < k) n->r = eraseRec(n->r, k, removed);
        else
        {
            removed = true;
            if (!n->l)
            {
                Node* r = n->r;
                delete n;
                return r;
            }
            if (!n->r)
            {
                Node* l = n->l;
                delete n;
                return l;
            }
            Node* s = minNode(n->r);
            n->key = s->key;
            bool dummy = false;
            n->r = eraseRec(n->r, s->key, dummy);
        }
        return n;
    }
    static int heightRec(Node* n)
    {
        return n ? 1 + std::max(heightRec(n->l), heightRec(n->r)) : 0;
    }
    static long long rangeRec(Node* n, const K& lo, const K& hi)
    {
        if (!n) return 0;
        long long c = 0;
        if (lo < n->key) c += rangeRec(n->l, lo, hi);
        if (!(n->key < lo) && !(hi < n->key)) ++c;
        if (n->key < hi) c += rangeRec(n->r, lo, hi);
        return c;
    }
    template <class F> static void inRec(Node* n, F& f)
    {
        if (!n) return;
        inRec(n->l, f);
        f(n->key);
        inRec(n->r, f);
    }
    template <class F> static void preRec(Node* n, F& f)
    {
        if (!n) return;
        f(n->key);
        preRec(n->l, f);
        preRec(n->r, f);
    }
    template <class F> static void postRec(Node* n, F& f)
    {
        if (!n) return;
        postRec(n->l, f);
        postRec(n->r, f);
        f(n->key);
    }

public:
    BST() : root_(nullptr), size_(0), cmp_(0) {}
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;
    ~BST()
    {
        destroy(root_);
    }

    bool insert(const K& k)
    {
        if (!root_)
        {
            root_ = new Node(k);
            ++size_;
            return true;
        }
        Node* c = root_;
        for (;;)
        {
            ++cmp_;
            if (k < c->key)
            {
                if (!c->l)
                {
                    c->l = new Node(k);
                    ++size_;
                    return true;
                }
                c = c->l;
            }
            else if (c->key < k)
            {
                if (!c->r)
                {
                    c->r = new Node(k);
                    ++size_;
                    return true;
                }
                c = c->r;
            }
            else return false;
        }
    }
    bool contains(const K& k) const
    {
        Node* c = root_;
        while (c)
        {
            ++cmp_;
            if (k < c->key) c = c->l;
            else if (c->key < k) c = c->r;
            else return true;
        }
        return false;
    }
    bool erase(const K& k)
    {
        bool removed = false;
        root_ = eraseRec(root_, k, removed);
        if (removed) --size_;
        return removed;
    }
    const K& min() const
    {
        if (!root_) throw std::underflow_error("BST empty");
        return minNode(root_)->key;
    }
    const K& max() const
    {
        if (!root_) throw std::underflow_error("BST empty");
        return maxNode(root_)->key;
    }
    long long rangeCount(const K& lo, const K& hi) const
    {
        return rangeRec(root_, lo, hi);
    }
    int height() const
    {
        return heightRec(root_);
    }
    std::size_t size() const
    {
        return size_;
    }
    long long comparisons() const
    {
        return cmp_;
    }

    template <class F> void inorder(F f) const
    {
        inRec(root_, f);
    }
    template <class F> void preorder(F f) const
    {
        preRec(root_, f);
    }
    template <class F> void postorder(F f) const
    {
        postRec(root_, f);
    }
    template <class F> void levelOrder(F f) const
    {
        if (!root_) return;
        Queue<Node*> q;
        q.enqueue(root_);
        while (!q.empty())
        {
            Node* n = q.dequeue();
            f(n->key);
            if (n->l) q.enqueue(n->l);
            if (n->r) q.enqueue(n->r);
        }
    }
};


template <typename K>
class AVL
{
    struct Node
    {
        K key;
        Node *l, *r;
        int h;
        explicit Node(const K& k) : key(k), l(nullptr), r(nullptr), h(1) {}
    };
    Node* root_;
    std::size_t size_;
    mutable long long cmp_;
    long long rotations_;

    static int H(Node* n)
    {
        return n ? n->h : 0;
    }
    static void upd(Node* n)
    {
        n->h = 1 + std::max(H(n->l), H(n->r));
    }
    static int bal(Node* n)
    {
        return n ? H(n->l) - H(n->r) : 0;
    }
    static void destroy(Node* n)
    {
        if (!n) return;
        destroy(n->l);
        destroy(n->r);
        delete n;
    }
    static Node* minNode(Node* n)
    {
        while (n->l) n = n->l;
        return n;
    }

    Node* rotR(Node* y)
    {
        Node* x = y->l;
        y->l = x->r;
        x->r = y;
        upd(y);
        upd(x);
        ++rotations_;
        return x;
    }
    Node* rotL(Node* x)
    {
        Node* y = x->r;
        x->r = y->l;
        y->l = x;
        upd(x);
        upd(y);
        ++rotations_;
        return y;
    }
    Node* rebalance(Node* n)
    {
        upd(n);
        int b = bal(n);
        if (b > 1)
        {
            if (bal(n->l) < 0) n->l = rotL(n->l);
            return rotR(n);
        }
        if (b < -1)
        {
            if (bal(n->r) > 0) n->r = rotR(n->r);
            return rotL(n);
        }
        return n;
    }
    Node* insertRec(Node* n, const K& k, bool& added)
    {
        if (!n)
        {
            added = true;
            return new Node(k);
        }
        ++cmp_;
        if (k < n->key) n->l = insertRec(n->l, k, added);
        else if (n->key < k) n->r = insertRec(n->r, k, added);
        else return n;
        return rebalance(n);
    }
    Node* eraseRec(Node* n, const K& k, bool& removed)
    {
        if (!n) return nullptr;
        if (k < n->key) n->l = eraseRec(n->l, k, removed);
        else if (n->key < k) n->r = eraseRec(n->r, k, removed);
        else
        {
            removed = true;
            if (!n->l || !n->r)
            {
                Node* c = n->l ? n->l : n->r;
                delete n;
                return c;
            }
            Node* s = minNode(n->r);
            n->key = s->key;
            bool d = false;
            n->r = eraseRec(n->r, s->key, d);
        }
        return rebalance(n);
    }
    static long long rangeRec(Node* n, const K& lo, const K& hi)
    {
        if (!n) return 0;
        long long c = 0;
        if (lo < n->key) c += rangeRec(n->l, lo, hi);
        if (!(n->key < lo) && !(hi < n->key)) ++c;
        if (n->key < hi) c += rangeRec(n->r, lo, hi);
        return c;
    }
    template <class F> static void inRec(Node* n, F& f)
    {
        if (!n) return;
        inRec(n->l, f);
        f(n->key);
        inRec(n->r, f);
    }

public:
    AVL() : root_(nullptr), size_(0), cmp_(0), rotations_(0) {}
    AVL(const AVL&) = delete;
    AVL& operator=(const AVL&) = delete;
    ~AVL()
    {
        destroy(root_);
    }

    bool insert(const K& k)
    {
        bool a = false;
        root_ = insertRec(root_, k, a);
        if (a) ++size_;
        return a;
    }
    bool erase(const K& k)
    {
        bool r = false;
        root_ = eraseRec(root_, k, r);
        if (r) --size_;
        return r;
    }
    bool contains(const K& k) const
    {
        Node* c = root_;
        while (c)
        {
            ++cmp_;
            if (k < c->key) c = c->l;
            else if (c->key < k) c = c->r;
            else return true;
        }
        return false;
    }
    const K& min() const
    {
        if (!root_) throw std::underflow_error("AVL empty");
        return minNode(root_)->key;
    }
    long long rangeCount(const K& lo, const K& hi) const
    {
        return rangeRec(root_, lo, hi);
    }
    int height() const
    {
        return H(root_);
    }
    std::size_t size() const
    {
        return size_;
    }
    long long comparisons() const
    {
        return cmp_;
    }
    long long rotations() const
    {
        return rotations_;
    }
    template <class F> void inorder(F f) const
    {
        inRec(root_, f);
    }
};



template <typename T>
class MinHeap
{
    DynamicArray<T> a_;

    void up(std::size_t i)
    {
        while (i > 0)
        {
            std::size_t p = (i - 1) / 2;
            if (a_[i] < a_[p])
            {
                std::swap(a_[i], a_[p]);
                i = p;
            }
            else break;
        }
    }
    void down(std::size_t i)
    {
        std::size_t n = a_.size();
        for (;;)
        {
            std::size_t l = 2 * i + 1, r = l + 1, m = i;
            if (l < n && a_[l] < a_[m]) m = l;
            if (r < n && a_[r] < a_[m]) m = r;
            if (m == i) break;
            std::swap(a_[i], a_[m]);
            i = m;
        }
    }

public:
    void push(const T& v)
    {
        a_.push_back(v);
        up(a_.size() - 1);
    }
    T pop()
    {
        if (a_.empty()) throw std::underflow_error("Heap empty");
        T top = a_[0];
        a_[0] = a_[a_.size() - 1];
        a_.pop_back();
        if (!a_.empty()) down(0);
        return top;
    }
    const T& top() const
    {
        if (a_.empty()) throw std::underflow_error("Heap empty");
        return a_[0];
    }
    bool empty() const
    {
        return a_.empty();
    }
    std::size_t size() const
    {
        return a_.size();
    }
};

}
