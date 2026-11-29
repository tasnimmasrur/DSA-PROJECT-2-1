
#pragma once
#include <string>
#include <vector>
#include "linear_structures.hpp"
#include "sort_vis.hpp"
#include "ui.hpp"

namespace linvis
{
using namespace ui;
using adapt::DynamicArray;


inline std::vector<int> toVec(const DynamicArray<int>& a)
{
    std::vector<int> v(a.size());
    for (size_t i = 0; i < a.size(); ++i) v[i] = a[i];
    return v;
}
inline void showArr(const DynamicArray<int>& a, const std::vector<std::pair<int, int>>& hl = {})
{
    std::cout << "\n  " << BOLD << "Array" << RST << "   size = " << a.size() << "   capacity = " << a.capacity() << "\n";
    if (a.empty())
    {
        note("(empty)");
        return;
    }
    if (a.size() <= 30)
    {
        std::vector<int> v = toVec(a), col(v.size(), 0);
        for (auto& h : hl) if (h.first >= 0 && h.first < (int)col.size()) col[(size_t)h.first] = h.second;
        drawCells(v, col, a.capacity() <= 30 ? (int)(a.capacity() - a.size()) : 0);
    }
    else
    {
        std::cout << "  " << GRN << "[";
        for (size_t i = 0; i < 12; ++i) std::cout << a[i] << ", ";
        std::cout << "...  (" << a.size() - 16 << " more)  ..., ";
        for (size_t i = a.size() - 4; i < a.size(); ++i) std::cout << a[i] << (i + 1 < a.size() ? ", " : "");
        std::cout << "]" << RST << "\n";
    }
}

inline void arrayModule()
{
    DynamicArray<int> a;
    for (int x :
            {
                2, 4, 8, 12, 16, 18
            }) a.push_back(x);
    std::vector<std::pair<int, int>> hl;
    for (;;)
    {
        title("ARRAY");
        showArr(a, hl);
        hl.clear();
        int c = menu({"Back", "Insert at index", "Append (add at end)", "Delete at index", "Delete by value",
                      "Linear search (step by step)", "Binary search (needs sorted)", "Update value at index",
                      "Sort (visual)", "Fill with random numbers", "Replace with my own numbers", "Clear"});
        try
        {
            if (c == 0) return;
            else if (c == 1)
            {
                int i = (int)askInt("Index", 0, (long long)a.size());
                int v = (int)askInt("Value", -1000000, 1000000);
                a.insertAt((size_t)i, v);
                hl.push_back({i, 2});
                good("Inserted. Every element after index " + std::to_string(i) + " shifted right: O(n).");
            }
            else if (c == 2)
            {
                int v = (int)askInt("Value", -1000000, 1000000);
                a.push_back(v);
                hl.push_back({(int)a.size() - 1, 2});
                good("Appended: O(1) amortized (capacity doubles when full).");
            }
            else if (c == 3)
            {
                if (a.empty())
                {
                    bad("Array is empty.");
                    pause();
                    continue;
                }
                int i = (int)askInt("Index", 0, (long long)a.size() - 1);
                std::cout << "\n  Deleting this one:\n";
                showArr(a, {{i, 3}});
                a.removeAt((size_t)i);
                good("Deleted. Elements after it shifted left: O(n).");
            }
            else if (c == 4)
            {
                int v = (int)askInt("Value to delete", -1000000, 1000000);
                long long i = a.indexOf(v);
                if (i < 0) bad("Value not found.");
                else
                {
                    showArr(a, {{(int)i, 3}});
                    a.removeAt((size_t)i);
                    good("Deleted first occurrence.");
                }
            }
            else if (c == 5)
            {
                int key = (int)askInt("Search value", -1000000, 1000000);
                int steps = 0;
                bool found = false;
                for (size_t i = 0; i < a.size(); ++i)
                {
                    ++steps;
                    if (a.size() <= 30)
                    {
                        std::vector<std::pair<int, int>> h;
                        for (size_t k = 0; k < i; ++k) h.push_back({(int)k, 6});
                        h.push_back({(int)i, a[i] == key ? 2 : 1});
                        showArr(a, h);
                        note("step " + std::to_string(steps) + ": is a[" + std::to_string(i) + "] = " + std::to_string(a[i]) + " equal to " + std::to_string(key) + " ?");
                        sleepMs(450);
                    }
                    if (a[i] == key)
                    {
                        found = true;
                        break;
                    }
                }
                if (found) good("Found after " + std::to_string(steps) + " comparisons.");
                else bad("Not found after " + std::to_string(steps) + " comparisons (checked everything: O(n)).");
                pause();
            }
            else if (c == 6)
            {
                std::vector<int> v = toVec(a);
                if (!adapt::isSorted(v))
                {
                    warn("Binary search only works on a SORTED array.");
                    if (!askYes("Sort the array first?")) continue;
                    adapt::quickSort(v);
                    a.clear();
                    for (int x : v) a.push_back(x);
                }
                int key = (int)askInt("Search value", -1000000, 1000000);
                long long lo = 0, hi = (long long)a.size() - 1;
                int steps = 0;
                bool found = false;
                while (lo <= hi)
                {
                    long long mid = lo + (hi - lo) / 2;
                    ++steps;
                    if (a.size() <= 30)
                    {
                        std::vector<std::pair<int, int>> h;
                        for (long long k = lo; k <= hi; ++k) h.push_back({(int)k, 4});
                        h.push_back({(int)mid, a[(size_t)mid] == key ? 2 : 1});
                        showArr(a, h);
                    }
                    std::string d = a[(size_t)mid] == key ? "FOUND" : (a[(size_t)mid] < key ? "too small -> go right" : "too big -> go left");
                    note("step " + std::to_string(steps) + ": lo=" + std::to_string(lo) + " hi=" + std::to_string(hi) + " mid=" + std::to_string(mid) + "  a[mid]=" + std::to_string(a[(size_t)mid]) + "  " + d);
                    if (a.size() <= 30) sleepMs(600);
                    if (a[(size_t)mid] == key)
                    {
                        found = true;
                        break;
                    }
                    if (a[(size_t)mid] < key) lo = mid + 1;
                    else hi = mid - 1;
                }
                if (found) good("Found in " + std::to_string(steps) + " steps: O(log n).");
                else bad("Not found after " + std::to_string(steps) + " steps.");
                pause();
            }
            else if (c == 7)
            {
                if (a.empty())
                {
                    bad("Array is empty.");
                    pause();
                    continue;
                }
                int i = (int)askInt("Index", 0, (long long)a.size() - 1);
                a.update((size_t)i, (int)askInt("New value", -1000000, 1000000));
                hl.push_back({i, 2});
                good("Updated: O(1).");
            }
            else if (c == 8)
            {
                std::vector<int> v = toVec(a);
                sortvis::sortAny(v);
                a.clear();
                for (int x : v) a.push_back(x);
            }
            else if (c == 9)
            {
                int n = (int)askInt("How many numbers", 1, 1000000, 10);
                int mx = (int)askInt("Max value", 1, 1000000, 99);
                a.clear();
                for (int i = 0; i < n; ++i) a.push_back(randInt(0, mx));
            }
            else if (c == 10)
            {
                std::vector<int> v = askList("Numbers", -1000000, 1000000);
                a.clear();
                for (int x : v) a.push_back(x);
            }
            else if (c == 11) a.clear();
        }
        catch (const std::exception& e)
        {
            bad(e.what());
            pause();
        }
    }
}


class VList
{
public:
    struct Node
    {
        int val;
        Node *next, *prev;
    };
    Node *head = nullptr, *tail = nullptr;
    size_t n = 0;
    bool dbl;
    explicit VList(bool d) : dbl(d) {}
    VList(const VList&) = delete;
    VList& operator=(const VList&) = delete;
    ~VList()
    {
        clear();
    }
    void clear()
    {
        while (head)
        {
            Node* t = head;
            head = head->next;
            delete t;
        }
        tail = nullptr;
        n = 0;
    }
    void pushBack(int v)
    {
        Node* x = new Node{v, nullptr, tail};
        if (tail) tail->next = x;
        else head = x;
        tail = x;
        ++n;
    }
    void pushFront(int v)
    {
        Node* x = new Node{v, head, nullptr};
        if (head) head->prev = x;
        else tail = x;
        head = x;
        ++n;
    }
    bool insertAt(size_t idx, int v)
    {
        if (idx > n) return false;
        if (idx == 0)
        {
            pushFront(v);
            return true;
        }
        if (idx == n)
        {
            pushBack(v);
            return true;
        }
        Node* p = head;
        for (size_t i = 0; i + 1 < idx; ++i) p = p->next;
        Node* x = new Node{v, p->next, p};
        p->next->prev = x;
        p->next = x;
        ++n;
        return true;
    }
    void unlink(Node* c)
    {
        if (c->prev) c->prev->next = c->next;
        else head = c->next;
        if (c->next) c->next->prev = c->prev;
        else tail = c->prev;
        delete c;
        --n;
    }
    bool removeAt(size_t idx)
    {
        if (idx >= n) return false;
        Node* c = head;
        for (size_t i = 0; i < idx; ++i) c = c->next;
        unlink(c);
        return true;
    }
    long long indexOf(int v) const
    {
        long long i = 0;
        for (Node* c = head; c; c = c->next, ++i) if (c->val == v) return i;
        return -1;
    }
    void reverse()
    {
        Node* c = head;
        std::swap(head, tail);
        while (c)
        {
            Node* nx = c->next;
            std::swap(c->next, c->prev);
            c = nx;
        }
    }
    std::vector<int> toVec() const
    {
        std::vector<int> v;
        for (Node* c = head; c; c = c->next) v.push_back(c->val);
        return v;
    }
};

inline void drawList(const std::vector<int>& v, const std::vector<int>& col, bool dbl)
{
    if (v.empty())
    {
        std::cout << "  " << CYN << "HEAD" << RST << " ─▶ " << DIM << "∅ (empty list)" << RST << "\n";
        return;
    }
    if (v.size() > 14)
    {
        std::cout << "  " << CYN << "HEAD" << RST << " ─▶ ";
        for (size_t i = 0; i < 8; ++i) std::cout << v[i] << (dbl ? " ⇄ " : " ─▶ ");
        std::cout << "... (" << v.size() - 11 << " more) ... ";
        for (size_t i = v.size() - 3; i < v.size(); ++i) std::cout << v[i] << (dbl ? " ⇄ " : " ─▶ ");
        std::cout << "∅\n";
        return;
    }
    int w = 2;
    for (int x : v) w = std::max(w, len(x) + 2);
    int nodeW = dbl ? w + 10 : w + 6, conn = dbl ? 3 : 2;
    int per = std::max(1, (100 - 8) / (nodeW + conn));
    int total = (int)v.size();
    for (int s = 0; s < total; s += per)
    {
        int e = std::min(total, s + per);
        std::string top(10, ' '), bot(10, ' ');
        std::string mid = (s == 0) ? std::string("  ") + CYN + "HEAD" + RST + " ─▶ " : std::string("    ···─▶ ");
        for (int k = s; k < e; ++k)
        {
            int c = k < (int)col.size() ? col[(size_t)k] : 0;
            std::string data = std::string(bg(c)) + ctr(std::to_string(v[(size_t)k]), w) + RST;
            bool last = (k == total - 1);
            std::string nextCell = last ? std::string(DIM) + " ∅ " + RST : std::string(YEL) + " ● " + RST;
            if (dbl)
            {
                std::string prevCell = (k == 0) ? std::string(DIM) + " ∅ " + RST : std::string(YEL) + " ● " + RST;
                top += std::string(GRN) + "┌───┬" + rep("─", w) + "┬───┐" + RST;
                mid += std::string(GRN) + "│" + RST + prevCell + GRN + "│" + RST + data + GRN + "│" + RST + nextCell + GRN + "│" + RST;
                bot += std::string(GRN) + "└───┴" + rep("─", w) + "┴───┘" + RST;
            }
            else
            {
                top += std::string(GRN) + "┌" + rep("─", w) + "┬───┐" + RST;
                mid += std::string(GRN) + "│" + RST + data + GRN + "│" + RST + nextCell + GRN + "│" + RST;
                bot += std::string(GRN) + "└" + rep("─", w) + "┴───┘" + RST;
            }
            if (k < e - 1)
            {
                top += std::string(conn, ' ');
                bot += std::string(conn, ' ');
                mid += dbl ? " ⇄ " : "─▶";
            }
        }
        std::cout << top << "\n" << mid << "\n" << bot << "\n";
    }
}

inline void showList(const VList& l, const std::vector<std::pair<int, int>>& hl = {})
{
    std::cout << "\n  " << BOLD << (l.dbl ? "Doubly Linked List" : "Singly Linked List") << RST << "   size = " << l.n;
    if (l.head) std::cout << "   head = " << l.head->val << "   tail = " << l.tail->val;
    std::cout << "\n";
    std::vector<int> v = l.toVec(), col(v.size(), 0);
    for (auto& h : hl) if (h.first >= 0 && h.first < (int)col.size()) col[(size_t)h.first] = h.second;
    drawList(v, col, l.dbl);
    if (l.dbl) note("each node: [prev | data | next]    ∅ = NULL");
    else note("each node: [data | next]    ∅ = NULL");
}

inline void listModule()
{
    int t = menu({"Back", "Singly linked list  (one pointer: next)", "Doubly linked list  (two pointers: prev + next)"}, "Type");
    if (t == 0) return;
    VList l(t == 2);
    for (int x :
            {
                10, 20, 30, 40
            }) l.pushBack(x);
    std::vector<std::pair<int, int>> hl;
    for (;;)
    {
        title(l.dbl ? "DOUBLY LINKED LIST" : "SINGLY LINKED LIST");
        showList(l, hl);
        hl.clear();
        std::vector<std::string> items = {"Back", "Insert at front (head)", "Insert at end (tail)", "Insert at index",
                                          "Delete front", "Delete end", "Delete by value", "Search (step by step)",
                                          "Reverse the list", "Fill random", "Clear"
                                         };
        if (l.dbl) items.push_back("Print backward (uses prev pointers)");
        int c = menu(items);
        if (c == 0) return;
        if (c == 1)
        {
            l.pushFront((int)askInt("Value", -1000000, 1000000));
            hl.push_back({0, 2});
            good("Inserted at head: O(1).");
        }
        else if (c == 2)
        {
            l.pushBack((int)askInt("Value", -1000000, 1000000));
            hl.push_back({(int)l.n - 1, 2});
            good(l.dbl ? "Inserted at tail: O(1)." : "Inserted at tail: O(1) because we keep a tail pointer.");
        }
        else if (c == 3)
        {
            int i = (int)askInt("Index", 0, (long long)l.n);
            l.insertAt((size_t)i, (int)askInt("Value", -1000000, 1000000));
            hl.push_back({i, 2});
            good("Inserted: walked to the index first = O(n).");
        }
        else if (c == 4)
        {
            if (!l.n) bad("List is empty.");
            else
            {
                l.removeAt(0);
                good("Deleted head: O(1).");
            }
        }
        else if (c == 5)
        {
            if (!l.n) bad("List is empty.");
            else
            {
                l.removeAt(l.n - 1);
                good(l.dbl ? "Deleted tail: O(1) (prev pointer)." : "Deleted tail: O(n) - singly list must walk to the node before the tail.");
            }
        }
        else if (c == 6)
        {
            int v = (int)askInt("Value to delete", -1000000, 1000000);
            long long i = l.indexOf(v);
            if (i < 0) bad("Value not found.");
            else
            {
                showList(l, {{(int)i, 3}});
                l.removeAt((size_t)i);
                good("Deleted first occurrence.");
            }
        }
        else if (c == 7)
        {
            int key = (int)askInt("Search value", -1000000, 1000000);
            std::vector<int> v = l.toVec();
            bool found = false;
            for (size_t i = 0; i < v.size(); ++i)
            {
                std::vector<std::pair<int, int>> h;
                for (size_t k = 0; k < i; ++k) h.push_back({(int)k, 6});
                h.push_back({(int)i, v[i] == key ? 2 : 1});
                if (v.size() <= 14)
                {
                    showList(l, h);
                    sleepMs(450);
                }
                note("visit node " + std::to_string(i) + " (value " + std::to_string(v[i]) + ")");
                if (v[i] == key)
                {
                    found = true;
                    break;
                }
            }
            if (found) good("Found. A linked list has no random access, so search is O(n).");
            else bad("Not found (walked the whole list).");
            pause();
        }
        else if (c == 8)
        {
            l.reverse();
            good("Reversed by flipping pointers: O(n), O(1) extra memory.");
        }
        else if (c == 9)
        {
            int n = (int)askInt("How many", 1, 100000, 6);
            l.clear();
            for (int i = 0; i < n; ++i) l.pushBack(randInt(0, 99));
        }
        else if (c == 10) l.clear();
        else if (c == 11)
        {
            std::cout << "\n  NULL";
            for (VList::Node* x = l.tail; x; x = x->prev) std::cout << " ⇄ " << x->val;
            std::cout << " ⇄ HEAD-side end\n";
            pause();
        }
    }
}


inline void drawStack(const DynamicArray<int>& s, int hl = 0)
{
    if (s.empty())
    {
        note("(empty stack)");
        return;
    }
    int w = 4;
    for (size_t i = 0; i < s.size(); ++i) w = std::max(w, len(s[i]) + 2);
    size_t shown = std::min<size_t>(s.size(), 10);
    std::cout << "    " << CYN << ctr("TOP", w + 2) << RST << "\n    " << CYN << ctr("↓", w + 2) << RST << "\n";
    std::cout << "   " << GRN << "┌" << rep("─", w) << "┐" << RST << "\n";
    for (size_t k = 0; k < shown; ++k)
    {
        size_t i = s.size() - 1 - k;
        std::cout << "   " << GRN << "│" << RST << bg(k == 0 ? hl : 0) << ctr(std::to_string(s[i]), w) << RST << GRN << "│" << RST << DIM << "  [" << i << "]" << RST << "\n";
        if (k + 1 < shown) std::cout << "   " << GRN << "├" << rep("─", w) << "┤" << RST << "\n";
    }
    std::cout << "   " << GRN << "└" << rep("─", w) << "┘" << RST << "\n";
    if (s.size() > shown) note("... " + std::to_string(s.size() - shown) + " more below");
}

inline bool balanced(const std::string& s, std::string& why)
{
    adapt::Stack<char> st;
    for (char c : s)
    {
        if (c == '(' || c == '[' || c == '{') st.push(c);
        else if (c == ')' || c == ']' || c == '}')
        {
            if (st.empty())
            {
                why = std::string("extra closing '") + c + "' with nothing open";
                return false;
            }
            char o = st.pop();
            if ((c == ')' && o != '(') || (c == ']' && o != '[') || (c == '}' && o != '{'))
            {
                why = std::string("'") + o + "' closed by '" + c + "'";
                return false;
            }
        }
    }
    if (!st.empty())
    {
        why = std::string("'") + st.peek() + "' was never closed";
        return false;
    }
    return true;
}

inline void stackModule()
{
    DynamicArray<int> s;
    for (int x :
            {
                16, 18, 25
            }) s.push_back(x);
    int hl = 0;
    std::string last;
    for (;;)
    {
        title("STACK  (LIFO: last in, first out)");
        std::cout << "\n";
        drawStack(s, hl);
        if (!last.empty()) std::cout << "  " << RED << last << RST << "\n";
        hl = 0;
        last.clear();
        std::cout << "  size = " << s.size() << "\n";
        int c = menu({"Back", "Push", "Pop", "Peek (look at top)", "Is empty?", "Fill random", "Clear",
                      "Demo: infix -> postfix -> result (real use of a stack)", "Demo: bracket checker"});
        if (c == 0) return;
        if (c == 1)
        {
            s.push_back((int)askInt("Value", -1000000, 1000000));
            hl = 2;
        }
        else if (c == 2)
        {
            if (s.empty()) bad("Stack underflow! nothing to pop.");
            else
            {
                last = "popped: " + std::to_string(s[s.size() - 1]);
                s.pop_back();
            }
        }
        else if (c == 3)
        {
            if (s.empty()) bad("Stack is empty.");
            else
            {
                hl = 1;
                good("top = " + std::to_string(s[s.size() - 1]) + " (not removed)");
            }
        }
        else if (c == 4) good(s.empty() ? "Yes, empty." : "No, it has " + std::to_string(s.size()) + " items.");
        else if (c == 5)
        {
            int n = (int)askInt("How many", 1, 1000, 5);
            s.clear();
            for (int i = 0; i < n; ++i) s.push_back(randInt(0, 99));
        }
        else if (c == 6) s.clear();
        else if (c == 7)
        {
            std::cout << DIM << "  Single-letter/digit operands, operators + - * / ^ and brackets.  Example: (2+3)*4-6/2" << RST << "\n";
            std::cout << YEL << "  Expression" << RST << ": ";
            std::string e = readLine();
            try
            {
                std::string pf = adapt::infixToPostfix(e);
                good("Postfix: " + pf);
                bool digitsOnly = true;
                for (char ch : pf) if (std::isalpha((unsigned char)ch)) digitsOnly = false;
                if (digitsOnly)
                {
                    char vb[64];
                    std::snprintf(vb, sizeof vb, "%g", adapt::evalPostfix(pf));
                    good(std::string("Value  : ") + vb);
                }
                else note("(letters are variables, so no numeric value)");
            }
            catch (const std::exception& ex)
            {
                bad(ex.what());
            }
            pause();
        }
        else if (c == 8)
        {
            std::cout << YEL << "  Type brackets (e.g. {[()]} or ([)])" << RST << ": ";
            std::string e = readLine(), why;
            if (balanced(e, why)) good("Balanced.");
            else bad("NOT balanced: " + why);
            pause();
        }
    }
}

// ================================ QUEUE =====================================
class CQ
{
public:
    int *buf, cap, head = 0, cnt = 0;
    explicit CQ(int c) : buf(new int[(size_t)c]()), cap(c) {}
    CQ(const CQ&) = delete;
    CQ& operator=(const CQ&) = delete;
    ~CQ()
    {
        delete[] buf;
    }
    bool push(int v)
    {
        if (cnt == cap) return false;
        buf[(head + cnt) % cap] = v;
        ++cnt;
        return true;
    }
    bool pop(int& v)
    {
        if (!cnt) return false;
        v = buf[head];
        head = (head + 1) % cap;
        --cnt;
        return true;
    }
};

inline void queueModule()
{
    int t = menu({"Back", "Simple queue (linked list based)", "Circular queue (fixed size, wrap-around)"}, "Type");
    if (t == 0) return;
    if (t == 1)
    {
        VList q(false);
        for (int x :
                {
                    5, 9, 14
                }) q.pushBack(x);
        std::string last;
        int hl = 0;
        for (;;)
        {
            title("QUEUE  (FIFO: first in, first out)");
            std::vector<int> v = q.toVec(), col(v.size(), 0);
            if (!v.empty())
            {
                col[0] = hl == 3 ? 3 : 1;
                if (hl == 2) col.back() = 2;
            }
            std::cout << "\n";
            if (v.empty()) note("(empty queue)");
            else
            {
                std::vector<std::string> lab(v.size());
                lab[0] = "FRONT";
                lab.back() = v.size() == 1 ? "FRONT=REAR" : "REAR";
                drawCells(v, col, 0, lab);
                note("dequeue removes from the FRONT, enqueue adds at the REAR");
            }
            if (!last.empty()) std::cout << "  " << RED << last << RST << "\n";
            last.clear();
            hl = 0;
            int c = menu({"Back", "Enqueue", "Dequeue", "Front (peek)", "Fill random", "Clear"});
            if (c == 0) return;
            if (c == 1)
            {
                q.pushBack((int)askInt("Value", -1000000, 1000000));
                hl = 2;
            }
            else if (c == 2)
            {
                if (!q.n) bad("Queue underflow!");
                else
                {
                    last = "dequeued: " + std::to_string(q.head->val);
                    q.removeAt(0);
                    hl = 0;
                }
            }
            else if (c == 3)
            {
                if (!q.n) bad("Queue is empty.");
                else good("front = " + std::to_string(q.head->val));
            }
            else if (c == 4)
            {
                int n = (int)askInt("How many", 1, 200, 5);
                q.clear();
                for (int i = 0; i < n; ++i) q.pushBack(randInt(0, 99));
            }
            else if (c == 5) q.clear();
        }
    }
    int cap = (int)askInt("Capacity", 2, 20, 6);
    CQ q(cap);
    std::string last;
    for (;;)
    {
        title("CIRCULAR QUEUE");
        std::cout << "\n  ";
        int w = 4;
        std::cout << GRN << "┌";
        for (int k = 0; k < cap; ++k) std::cout << rep("─", w) << (k < cap - 1 ? "┬" : "┐");
        std::cout << RST << "\n  ";
        for (int k = 0; k < cap; ++k)
        {
            bool filled = ((k - q.head + cap) % cap) < q.cnt;
            std::cout << GRN << "│" << RST;
            if (filled)
            {
                int pos = (k - q.head + cap) % cap;
                std::cout << bg(pos == 0 ? 1 : (pos == q.cnt - 1 ? 2 : 0)) << ctr(std::to_string(q.buf[k]), w) << RST;
            }
            else std::cout << DIM << ctr("·", w) << RST;
        }
        std::cout << GRN << "│" << RST << "\n  " << GRN << "└";
        for (int k = 0; k < cap; ++k) std::cout << rep("─", w) << (k < cap - 1 ? "┴" : "┘");
        std::cout << RST << "\n  ";
        for (int k = 0; k < cap; ++k) std::cout << DIM << ctr(std::to_string(k), w + 1) << RST;
        std::cout << "\n  ";
        for (int k = 0; k < cap; ++k)
        {
            std::string l;
            if (q.cnt && k == q.head) l += "F";
            if (q.cnt && k == (q.head + q.cnt - 1) % cap) l += "R";
            std::cout << CYN << ctr(l, w + 1) << RST;
        }
        std::cout << "\n";
        note("F = front (yellow)   R = rear = last item (green)   next free slot = (head+count) % capacity = " + std::to_string((q.head + q.cnt) % cap));
        std::cout << "  head = " << q.head << "   count = " << q.cnt << (q.cnt == cap ? RED : "") << (q.cnt == cap ? "   FULL" : "") << RST << "\n";
        if (!last.empty()) std::cout << "  " << RED << last << RST << "\n";
        last.clear();
        int c = menu({"Back", "Enqueue", "Dequeue", "Fill random", "Clear"});
        if (c == 0) return;
        if (c == 1)
        {
            int v2 = (int)askInt("Value", -999, 9999);
            if (!q.push(v2)) bad("Queue FULL (overflow)!");
        }
        else if (c == 2)
        {
            int v2 = 0;
            if (!q.pop(v2)) bad("Queue underflow!");
            else last = "dequeued: " + std::to_string(v2);
        }
        else if (c == 3)
        {
            q.head = q.cnt = 0;
            int n = (int)askInt("How many", 1, cap, cap / 2);
            for (int i = 0; i < n; ++i) q.push(randInt(0, 99));
        }
        else if (c == 4) q.head = q.cnt = 0;
    }
}

}
