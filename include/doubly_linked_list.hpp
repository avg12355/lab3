#pragma once
#include <cstddef>
#include <iterator>
#include <stdexcept>
#include <type_traits>
#include <utility>

template <typename T>
class DoublyLinkedList {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;
        explicit Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
    };

    Node* m_head = nullptr;
    Node* m_tail = nullptr;
    size_t m_size = 0;

    void clear() {
        Node* cur = m_head;
        while (cur) {
            Node* next = cur->next;
            delete cur;
            cur = next;
        }
        m_head = m_tail = nullptr;
        m_size = 0;
    }

public:
    class iterator {
    private:
        Node* m_node;
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        explicit iterator(Node* node = nullptr) : m_node(node) {}

        T& operator*() const { return m_node->data; }
        T* operator->() const { return &m_node->data; }

        iterator& operator++() { m_node = m_node->next; return *this; }
        iterator operator++(int) { iterator tmp = *this; ++(*this); return tmp; }

        iterator& operator--() { m_node = m_node->prev; return *this; }
        iterator operator--(int) { iterator tmp = *this; --(*this); return tmp; }

        bool operator==(const iterator& other) const { return m_node == other.m_node; }
        bool operator!=(const iterator& other) const { return !(*this == other); }

        T& get() const { return m_node->data; }
    };

    class const_iterator {
    private:
        const Node* m_node;
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        explicit const_iterator(const Node* node = nullptr) : m_node(node) {}

        const T& operator*() const { return m_node->data; }
        const T* operator->() const { return &m_node->data; }

        const_iterator& operator++() { m_node = m_node->next; return *this; }
        const_iterator operator++(int) { const_iterator tmp = *this; ++(*this); return tmp; }

        const_iterator& operator--() { m_node = m_node->prev; return *this; }
        const_iterator operator--(int) { const_iterator tmp = *this; --(*this); return tmp; }

        bool operator==(const const_iterator& other) const { return m_node == other.m_node; }
        bool operator!=(const const_iterator& other) const { return !(*this == other); }

        const T& get() const { return m_node->data; }
    };

    explicit DoublyLinkedList() : m_head(nullptr), m_tail(nullptr), m_size(0) {}

    DoublyLinkedList(DoublyLinkedList&& other) noexcept
        : m_head(other.m_head), m_tail(other.m_tail), m_size(other.m_size) {
        other.m_head = other.m_tail = nullptr;
        other.m_size = 0;
    }

    ~DoublyLinkedList() { clear(); }

    DoublyLinkedList& operator=(DoublyLinkedList&& other)
        noexcept(std::is_nothrow_move_assignable_v<T>) {
        if (this != &other) {
            clear();
            m_head = other.m_head;
            m_tail = other.m_tail;
            m_size = other.m_size;
            other.m_head = other.m_tail = nullptr;
            other.m_size = 0;
        }
        return *this;
    }

    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    size_t size() const { return m_size; }
    bool empty() const { return m_size == 0; }

    void push_back(const T& value) {
        Node* node = new Node(value);
        if (!m_tail) {
            m_head = m_tail = node;
        } else {
            node->prev = m_tail;
            m_tail->next = node;
            m_tail = node;
        }
        ++m_size;
    }

    void insert(size_t index, const T& value) {
        if (index > m_size) throw std::out_of_range("insert index");
        if (index == m_size) {
            push_back(value);
            return;
        }

        Node* cur = m_head;
        for (size_t i = 0; i < index; ++i) cur = cur->next;

        Node* node = new Node(value);
        node->next = cur;
        node->prev = cur->prev;

        if (cur->prev) cur->prev->next = node;
        else m_head = node;

        cur->prev = node;
        ++m_size;
    }

    void erase(size_t index) {
        if (index >= m_size) throw std::out_of_range("erase index");

        Node* cur = m_head;
        for (size_t i = 0; i < index; ++i) cur = cur->next;

        if (cur->prev) cur->prev->next = cur->next;
        else m_head = cur->next;

        if (cur->next) cur->next->prev = cur->prev;
        else m_tail = cur->prev;

        delete cur;
        --m_size;
    }

    T& operator[](size_t index) {
        if (index >= m_size) throw std::out_of_range("operator[] index");
        Node* cur = m_head;
        for (size_t i = 0; i < index; ++i) cur = cur->next;
        return cur->data;
    }

    const T& operator[](size_t index) const {
        if (index >= m_size) throw std::out_of_range("operator[] index");
        const Node* cur = m_head;
        for (size_t i = 0; i < index; ++i) cur = cur->next;
        return cur->data;
    }

    iterator begin() { return iterator(m_head); }
    iterator end() { return iterator(nullptr); }
    const_iterator begin() const { return const_iterator(m_head); }
    const_iterator end() const { return const_iterator(nullptr); }
};