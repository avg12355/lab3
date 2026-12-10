#pragma once

#include <cstddef>
#include <iterator>
#include <stdexcept>
#include <type_traits>
#include <utility>

template <typename T>
class SinglyLinkedList {
private:
    struct Node {
        T data;
        Node* next;
        explicit Node(const T& value) : data(value), next(nullptr) {}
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
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        explicit iterator(Node* node = nullptr) : m_node(node) {}
        T& operator*() const { return m_node->data; }
        T* operator->() const { return &m_node->data; }
        iterator& operator++() {if (m_node) m_node = m_node->next; return *this; }
        iterator operator++(int) { iterator tmp = *this; ++(*this); return tmp; }

        bool operator==(const iterator& other) const { return m_node == other.m_node; }
        bool operator!=(const iterator& other) const { return !(*this == other); }

        T& get() const { return m_node->data; }
    };

    class const_iterator {
    private:
        const Node* m_node;
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        explicit const_iterator(const Node* node = nullptr) : m_node(node) {}

        const T& operator*() const { return m_node->data; }
        const T* operator->() const { return &m_node->data; }

        const_iterator& operator++() { m_node = m_node->next; return *this; }
        const_iterator operator++(int) { const_iterator tmp = *this; ++(*this); return tmp; }

        bool operator==(const const_iterator& other) const { return m_node == other.m_node; }
        bool operator!=(const const_iterator& other) const { return !(*this == other); }

        const T& get() const { return m_node->data; }
    };

    explicit SinglyLinkedList() : m_head(nullptr), m_tail(nullptr), m_size(0) {}

    SinglyLinkedList(SinglyLinkedList&& other) noexcept
        : m_head(other.m_head), m_tail(other.m_tail), m_size(other.m_size) {
        other.m_head = other.m_tail = nullptr;
        other.m_size = 0;
    }

    ~SinglyLinkedList() { clear(); }

    SinglyLinkedList& operator=(SinglyLinkedList&& other)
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

    SinglyLinkedList(const SinglyLinkedList&) = delete;
    SinglyLinkedList& operator=(const SinglyLinkedList&) = delete;

    size_t size() const { return m_size; }
    bool empty() const { return m_size == 0; }

    void push_back(const T& value) {
        Node* node = new Node(value);
        if (!m_tail) {
            m_head = m_tail = node;
        } else {
            m_tail->next = node;
            m_tail = node;
        }
        ++m_size;
    }

    void insert(size_t index, const T& value) {
        if (index > m_size) throw std::out_of_range("insert index");

        if (index == 0) {
            Node* node = new Node(value);
            node->next = m_head;
            m_head = node;
            if (!m_tail) m_tail = node;
            ++m_size;
            return;
        }

        if (index == m_size) {
            push_back(value);
            return;
        }

        Node* prev = m_head;
        for (size_t i = 0; i < index - 1; ++i) prev = prev->next;

        Node* node = new Node(value);
        node->next = prev->next;
        prev->next = node;
        ++m_size;
    }

    void erase(size_t index) {
        if (index >= m_size) throw std::out_of_range("erase index");

        if (index == 0) {
            Node* to_del = m_head;
            m_head = m_head->next;
            if (!m_head) m_tail = nullptr;
            delete to_del;
            --m_size;
            return;
        }

        Node* prev = m_head;
        for (size_t i = 0; i < index - 1; ++i) prev = prev->next;

        Node* to_del = prev->next;
        prev->next = to_del->next;
        if (to_del == m_tail) m_tail = prev;

        delete to_del;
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