#pragma once

#include <cstddef>
#include <initializer_list>
#include <iterator>
#include <stdexcept>
#include <type_traits>
#include <utility>

template <typename T>
class my_vector {
public:
    template <bool IsConst>
    class my_iterator;

    using value_type = T;
    using size_type = std::size_t;
    using iterator = my_iterator<false>;
    using const_iterator = my_iterator<true>;

    my_vector() noexcept = default;

    explicit my_vector(size_type n) {
        // TODO: выделить память для n элементов
    }

    my_vector(size_type n, const T& value) {
        // TODO: n копий value
    }

    my_vector(const my_vector& other) {
        // TODO: копирующий конструктор
    }

    my_vector(my_vector&& other) noexcept {
        // TODO: конструктор перемещения
    }

    ~my_vector() {
        //деструктор
        delete[] data_;
    }

    my_vector& operator=(const my_vector& other) {
        // TODO: оператор копирования
    }

    my_vector& operator=(my_vector&& other) noexcept {
        // TODO: оператор перемещения
    }

    T& operator[](size_type i)       noexcept;
    const T& operator[](size_type i) const noexcept;

    T& at(size_type i) {
        // TODO: проверить i < size_, иначе throw std::out_of_range
    }
    const T& at(size_type i) const {
        // TODO
        return data_[i];
    }

    T& front()       noexcept;
    const T& front() const noexcept;
    T& back()        noexcept;
    const T& back()  const noexcept;

    size_type size()     const noexcept;
    size_type capacity() const noexcept;
    bool      empty()    const noexcept;

    void reserve(size_type new_cap);
    void resize(size_type new_size);
    void resize(size_type new_size, const T& value);
    void clear() noexcept;

    void push_back(const T& value);
    void push_back(T&& value);
    void pop_back();
    void swap(my_vector& other) noexcept;

    iterator       begin()        noexcept;
    iterator       end()          noexcept;
    const_iterator begin()  const noexcept;
    const_iterator end()    const noexcept;
    const_iterator cbegin() const noexcept;
    const_iterator cend()   const noexcept;

private:
    T* data_ = nullptr;
    size_type size_ = 0;
    size_type capacity_ = 0;
};

template <typename T>
bool operator==(const my_vector<T>& a, const my_vector<T>& b) {
    // TODO: размеры равны и все элементы равны
}

template <typename T>
bool operator!=(const my_vector<T>& a, const my_vector<T>& b) {
    return !(a == b);
}
