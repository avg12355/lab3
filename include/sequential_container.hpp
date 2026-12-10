#pragma once
#include <cstddef>
#include <stdexcept>
#include <type_traits>
#include <utility>

template <typename T>
class SequentialContainer {
private:
    T* m_data = nullptr;
    size_t m_size = 0;
    size_t m_capacity = 0;

        static size_t next_capacity(size_t current) {
        if (current == 0) return 1;
        return current + current / 2 + 1; 
    }

    void ensure_capacity_for_one() {
        if (m_size == m_capacity) {
            size_t new_cap = next_capacity(m_capacity);
            T* new_data = new T[new_cap];
            for (size_t i = 0; i < m_size; ++i) {
                new_data[i] = std::move(m_data[i]);
            }
            delete[] m_data;
            m_data = new_data;
            m_capacity = new_cap;
        }
    }

public:
    explicit SequentialContainer() : m_data(nullptr), m_size(0), m_capacity(0) {}

    SequentialContainer(SequentialContainer&& other) noexcept
        : m_data(other.m_data), m_size(other.m_size), m_capacity(other.m_capacity) {
        other.m_data = nullptr;
        other.m_size = 0;
        other.m_capacity = 0;
    }

    ~SequentialContainer() {
        delete[] m_data;
    }

    SequentialContainer& operator=(SequentialContainer&& other)
        noexcept(std::is_nothrow_move_assignable_v<T>) {
        if (this != &other) {
            delete[] m_data;
            m_data = other.m_data;
            m_size = other.m_size;
            m_capacity = other.m_capacity;
            other.m_data = nullptr;
            other.m_size = 0;
            other.m_capacity = 0;
        }
        return *this;
    }

    SequentialContainer(const SequentialContainer&) = delete;
    SequentialContainer& operator=(const SequentialContainer&) = delete;

    size_t size() const { return m_size; }
    bool empty() const { return m_size == 0; }

    void push_back(const T& value) {
        ensure_capacity_for_one();
        m_data[m_size++] = value;
    }

    void insert(size_t index, const T& value) {
        if (index > m_size) throw std::out_of_range("insert index");
        ensure_capacity_for_one();
        for (size_t i = m_size; i > index; --i) {
            m_data[i] = std::move(m_data[i - 1]);
        }
        m_data[index] = value;
        ++m_size;
    }

    void erase(size_t index) {
        if (index >= m_size) throw std::out_of_range("erase index");
        for (size_t i = index; i + 1 < m_size; ++i) {
            m_data[i] = std::move(m_data[i + 1]);
        }
        --m_size;
    }

    T& operator[](size_t index) { return m_data[index]; }
    const T& operator[](size_t index) const { return m_data[index]; }

    class iterator {
    private:
        T* m_ptr;
    public:
        using iterator_category = std::forward_iterator_tag; 
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        explicit iterator(T* ptr = nullptr) : m_ptr(ptr) {}

        T& operator*() const { return *m_ptr; }
        T& get() const { return *m_ptr; }

        iterator& operator++() { ++m_ptr; return *this; }
        iterator operator++(int) { iterator tmp = *this; ++(*this); return tmp; }

        bool operator==(const iterator& other) const { return m_ptr == other.m_ptr; }
        bool operator!=(const iterator& other) const { return m_ptr != other.m_ptr; }
    };

    class const_iterator {
    private:
        const T* m_ptr;
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        explicit const_iterator(const T* ptr = nullptr) : m_ptr(ptr) {}

        const T& operator*() const { return *m_ptr; }
        const T& get() const { return *m_ptr; }

        const_iterator& operator++() { ++m_ptr; return *this; }
        const_iterator operator++(int) { const_iterator tmp = *this; ++(*this); return tmp; }

        bool operator==(const const_iterator& other) const { return m_ptr == other.m_ptr; }
        bool operator!=(const const_iterator& other) const { return m_ptr != other.m_ptr; }
    };

    iterator begin() { return iterator(m_data); }
    iterator end() { return iterator(m_data + m_size); }
    const_iterator begin() const { return const_iterator(m_data); }
    const_iterator end() const { return const_iterator(m_data + m_size); }
};