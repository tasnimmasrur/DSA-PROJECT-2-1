#pragma once
#include <cmath>
#include <cctype>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

namespace adapt
{

template <typename T>
class DynamicArray
{
    T* data_;
    std::size_t size_, cap_;

    void reserve(std::size_t newCap)
    {
        T* nd = new T[newCap];
        for (std::size_t i = 0; i < size_; ++i) nd[i] = data_[i];
        delete[] data_;
        data_ = nd;
        cap_ = newCap;
    }

public:
    DynamicArray() : data_(nullptr), size_(0), cap_(0) {}
    DynamicArray(const DynamicArray& o) : data_(nullptr), size_(0), cap_(0)
    {
        if (o.size_)
        {
            reserve(o.cap_);
            for (std::size_t i = 0; i < o.size_; ++i) data_[i] = o.data_[i];
            size_ = o.size_;
        }
    }
    DynamicArray& operator=(DynamicArray o)
    {
        std::swap(data_, o.data_);
        std::swap(size_, o.size_);
        std::swap(cap_, o.cap_);
        return *this;
    }
    ~DynamicArray()
    {
        delete[] data_;
    }

    void push_back(const T& v)
    {
        if (size_ == cap_) reserve(cap_ ? cap_ * 2 : 4);
        data_[size_++] = v;
    }
    void pop_back()
    {
        if (!size_) throw std::underflow_error("DynamicArray: empty");
        --size_;
    }
    void insertAt(std::size_t idx, const T& v)
    {
        if (idx > size_) throw std::out_of_range("DynamicArray::insertAt");
        if (size_ == cap_) reserve(cap_ ? cap_ * 2 : 4);
        for (std::size_t i = size_; i > idx; --i) data_[i] = data_[i - 1];
        data_[idx] = v;
        ++size_;
    }
    void removeAt(std::size_t idx)
    {
        if (idx >= size_) throw std::out_of_range("DynamicArray::removeAt");
        for (std::size_t i = idx; i + 1 < size_; ++i) data_[i] = data_[i + 1];
        --size_;
    }
    long long indexOf(const T& v) const
    {
        for (std::size_t i = 0; i < size_; ++i)
            if (data_[i] == v) return (long long)i;
        return -1;
    }
    void update(std::size_t idx, const T& v)
    {
        at(idx) = v;
    }

    T& at(std::size_t i)
    {
        if (i >= size_) throw std::out_of_range("DynamicArray::at");
        return data_[i];
    }
    const T& at(std::size_t i) const
    {
        if (i >= size_) throw std::out_of_range("DynamicArray::at");
        return data_[i];
    }
    T& operator[](std::size_t i)
    {
        return data_[i];
    }
    const T& operator[](std::size_t i) const
    {
        return data_[i];
    }

    std::size_t size() const
    {
        return size_;
    }
    std::size_t capacity() const
    {
        return cap_;
    }
    bool empty() const
    {
        return size_ == 0;
    }
    void clear()
    {
        size_ = 0;
    }
    void print(std::ostream& os = std::cout) const
    {
        os << "[";
        for (std::size_t i = 0; i < size_; ++i) os << (i ? ", " : "") << data_[i];
        os << "]\n";
    }
};

template <typename T>
class LinkedList
{
    struct Node
    {
        T val;
        Node* next;
        explicit Node(const T& v) : val(v), next(nullptr) {}
    };
    Node* head_;
    Node* tail_;
    std::size_t size_;

public:
    LinkedList() : head_(nullptr), tail_(nullptr), size_(0) {}
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;
    ~LinkedList()
    {
        clear();
    }

    void push_front(const T& v)
    {
        Node* n = new Node(v);
        n->next = head_;
        head_ = n;
        if (!tail_) tail_ = n;
        ++size_;
    }
    void push_back(const T& v)
    {
        Node* n = new Node(v);
        if (tail_) tail_->next = n;
        else head_ = n;
        tail_ = n;
        ++size_;
    }
    void insertAt(std::size_t idx, const T& v)
    {
        if (idx > size_) throw std::out_of_range("LinkedList::insertAt");
        if (idx == 0) return push_front(v);
        if (idx == size_) return push_back(v);
        Node* prev = head_;
        for (std::size_t i = 0; i + 1 < idx; ++i) prev = prev->next;
        Node* n = new Node(v);
        n->next = prev->next;
        prev->next = n;
        ++size_;
    }

    bool removeValue(const T& v)
    {
        Node* prev = nullptr;
        Node* cur = head_;
        while (cur && !(cur->val == v))
        {
            prev = cur;
            cur = cur->next;
        }
        if (!cur) return false;
        if (prev) prev->next = cur->next;
        else head_ = cur->next;
        if (cur == tail_) tail_ = prev;
        delete cur;
        --size_;
        return true;
    }
    long long search(const T& v) const
    {
        long long i = 0;
        for (Node* c = head_; c; c = c->next, ++i)
            if (c->val == v) return i;
        return -1;
    }
    void reverse()
    {
        Node* prev = nullptr;
        Node* cur = head_;
        tail_ = head_;
        while (cur)
        {
            Node* nx = cur->next;
            cur->next = prev;
            prev = cur;
            cur = nx;
        }
        head_ = prev;
    }
    void clear()
    {
        while (head_)
        {
            Node* t = head_;
            head_ = head_->next;
            delete t;
        }
        tail_ = nullptr;
        size_ = 0;
    }
    std::size_t size() const
    {
        return size_;
    }
    bool empty() const
    {
        return size_ == 0;
    }
    void print(std::ostream& os = std::cout) const
    {
        for (Node* c = head_; c; c = c->next) os << c->val << " -> ";
        os << "NULL\n";
    }
};

template <typename T>
class DoublyLinkedList
{
    struct Node
    {
        T val;
        Node *prev, *next;
        explicit Node(const T& v) : val(v), prev(nullptr), next(nullptr) {}
    };
    Node *head_, *tail_;
    std::size_t size_;

public:
    DoublyLinkedList() : head_(nullptr), tail_(nullptr), size_(0) {}
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;
    ~DoublyLinkedList()
    {
        while (head_)
        {
            Node* t = head_;
            head_ = head_->next;
            delete t;
        }
    }
    void push_back(const T& v)
    {
        Node* n = new Node(v);
        n->prev = tail_;
        if (tail_) tail_->next = n;
        else head_ = n;
        tail_ = n;
        ++size_;
    }
    void push_front(const T& v)
    {
        Node* n = new Node(v);
        n->next = head_;
        if (head_) head_->prev = n;
        else tail_ = n;
        head_ = n;
        ++size_;
    }
    bool removeValue(const T& v)
    {
        for (Node* c = head_; c; c = c->next)
        {
            if (c->val == v)
            {
                if (c->prev) c->prev->next = c->next;
                else head_ = c->next;
                if (c->next) c->next->prev = c->prev;
                else tail_ = c->prev;
                delete c;
                --size_;
                return true;
            }
        }
        return false;
    }
    std::size_t size() const
    {
        return size_;
    }
    void printForward(std::ostream& os = std::cout) const
    {
        for (Node* c = head_; c; c = c->next) os << c->val << " <-> ";
        os << "NULL\n";
    }
    void printBackward(std::ostream& os = std::cout) const
    {
        for (Node* c = tail_; c; c = c->prev) os << c->val << " <-> ";
        os << "NULL\n";
    }
};

template <typename T>
class Stack
{
    DynamicArray<T> a_;

public:
    void push(const T& v)
    {
        a_.push_back(v);
    }
    T pop()
    {
        if (a_.empty()) throw std::underflow_error("Stack underflow");
        T v = a_[a_.size() - 1];
        a_.pop_back();
        return v;
    }
    const T& peek() const
    {
        if (a_.empty()) throw std::underflow_error("Stack is empty");
        return a_[a_.size() - 1];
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

template <typename T>
class Queue
{
    struct Node
    {
        T val;
        Node* next;
        explicit Node(const T& v) : val(v), next(nullptr) {}
    };
    Node *head_, *tail_;
    std::size_t size_;

public:
    Queue() : head_(nullptr), tail_(nullptr), size_(0) {}
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;
    ~Queue()
    {
        while (head_)
        {
            Node* t = head_;
            head_ = head_->next;
            delete t;
        }
    }

    void enqueue(const T& v)
    {
        Node* n = new Node(v);
        if (tail_) tail_->next = n;
        else head_ = n;
        tail_ = n;
        ++size_;
    }
    T dequeue()
    {
        if (!head_) throw std::underflow_error("Queue underflow");
        Node* t = head_;
        T v = t->val;
        head_ = head_->next;
        if (!head_) tail_ = nullptr;
        delete t;
        --size_;
        return v;
    }
    const T& front() const
    {
        if (!head_) throw std::underflow_error("Queue is empty");
        return head_->val;
    }
    bool empty() const
    {
        return size_ == 0;
    }
    std::size_t size() const
    {
        return size_;
    }
};

template <typename T>
class CircularQueue
{
    T* buf_;
    std::size_t cap_, head_, count_;

public:
    explicit CircularQueue(std::size_t cap) : buf_(new T[cap]), cap_(cap), head_(0), count_(0) {}
    CircularQueue(const CircularQueue&) = delete;
    CircularQueue& operator=(const CircularQueue&) = delete;
    ~CircularQueue()
    {
        delete[] buf_;
    }

    void enqueue(const T& v)
    {
        if (count_ == cap_) throw std::overflow_error("CircularQueue full");
        buf_[(head_ + count_) % cap_] = v;  // wrap-around
        ++count_;
    }
    T dequeue()
    {
        if (!count_) throw std::underflow_error("CircularQueue empty");
        T v = buf_[head_];
        head_ = (head_ + 1) % cap_;
        --count_;
        return v;
    }
    const T& front() const
    {
        if (!count_) throw std::underflow_error("CircularQueue empty");
        return buf_[head_];
    }
    bool isFull() const
    {
        return count_ == cap_;
    }
    bool isEmpty() const
    {
        return count_ == 0;
    }
    std::size_t size() const
    {
        return count_;
    }
};

inline int precedence(char c)
{
    switch (c)
    {
    case '+':
    case '-':
        return 1;
    case '*':
    case '/':
        return 2;
    case '^':
        return 3;
    default:
        return 0;
    }
}


inline std::string infixToPostfix(const std::string& expr)
{
    Stack<char> st;
    std::string out;
    for (char c : expr)
    {
        if (std::isspace((unsigned char)c)) continue;
        if (std::isalnum((unsigned char)c))
        {
            out += c;
        }
        else if (c == '(')
        {
            st.push(c);
        }
        else if (c == ')')
        {
            while (!st.empty() && st.peek() != '(') out += st.pop();
            if (st.empty()) throw std::runtime_error("Mismatched parentheses");
            st.pop();
        }
        else if (precedence(c))
        {
            while (!st.empty() && st.peek() != '(' &&
                    (precedence(st.peek()) > precedence(c) ||
                     (precedence(st.peek()) == precedence(c) && c != '^')))
                out += st.pop();
            st.push(c);
        }
        else
        {
            throw std::runtime_error(std::string("Invalid character: ") + c);
        }
    }
    while (!st.empty())
    {
        char t = st.pop();
        if (t == '(') throw std::runtime_error("Mismatched parentheses");
        out += t;
    }
    return out;
}


inline double evalPostfix(const std::string& pf)
{
    Stack<double> st;
    for (char c : pf)
    {
        if (std::isdigit((unsigned char)c))
        {
            st.push(c - '0');
        }
        else if (std::isalpha((unsigned char)c))
        {
            throw std::runtime_error("Cannot evaluate: variable operands");
        }
        else
        {
            double b = st.pop(), a = st.pop();
            switch (c)
            {
            case '+':
                st.push(a + b);
                break;
            case '-':
                st.push(a - b);
                break;
            case '*':
                st.push(a * b);
                break;
            case '/':
                if (b == 0) throw std::runtime_error("Division by zero");
                st.push(a / b);
                break;
            case '^':
                st.push(std::pow(a, b));
                break;
            default:
                throw std::runtime_error("Bad operator");
            }
        }
    }
    return st.pop();
}

}
