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

    explicit my_vector(size_type n) : size_(n), capacity_(n) {
        //выделить память для n элементов
        if (n==0){
            data_ = nullptr;
        } else {
            data_ = new T[n]();
        }
    }

    my_vector(size_type n, const T& value) : my_vector(n) {
        //n копий value
        for (size_type idx = 0; idx<n; idx++) {
            data_[idx] = value;
        }
    }

    my_vector(const my_vector& other) : my_vector(other.size_) {
        //копирующий конструктор
        // for (size_type idx = 0; idx < size_; idx++) {
        //     data_[idx] = other[idx];
        // }
        std::copy(other.data_, other.data_+size_, data_);
    }

    my_vector(my_vector&& other) noexcept : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
            //конструктор перемещения
            other.data_ = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        }

    ~my_vector() {
        //деструктор
        delete[] data_;
    }

    void swap(my_vector& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

    my_vector& operator=(const my_vector& other) {
        // оператор копирования

        // delete[] data_;
        // data_ = new T[other.size_];
        // size_ = other.size_;
        // for (size_type idx = 0; idx < size_; idx++) {
        //     data_[idx] = other.data_[idx];
        // }

        my_vector tmp(other);
        swap(tmp);

        return *this;
    }

    my_vector& operator=(my_vector&& other) noexcept {
        //оператор перемещения
        my_vector tmp(std::move(other));
        swap(tmp);

        return *this;
    }

    T& operator[](size_type i)       noexcept {
        return data_[i];
    }
    const T& operator[](size_type i) const noexcept {
        return data_[i];
    }

    T& at(size_type i) {
        //проверить i < size_, иначе throw std::out_of_range
        if (i < size_) {
            return data_[i];
        } else {
            throw std::out_of_range("i>size_");
        }
    }
    const T& at(size_type i) const {
        if (i < size_) {
            return data_[i];
        }
        else {
            throw std::out_of_range("i>size_");
        }
    }

    T& front()       noexcept {
        return data_[0];
    }
    const T& front() const noexcept {
        return data_[0];
    }
    T& back()        noexcept {
        return data_[size_-1];
    }
    const T& back()  const noexcept {
        return data_[size_-1];
    }

    size_type size()     const noexcept {
        return size_;
    }
    size_type capacity() const noexcept {
        return capacity_;
    }
    bool      empty()    const noexcept {
        return (size_==0);
    }

    void reserve(size_type new_cap);
    void resize(size_type new_size);
    void resize(size_type new_size, const T& value);
    void clear() noexcept;

    void push_back(const T& value);
    void push_back(T&& value);
    void pop_back();
    // void swap(my_vector& other) noexcept;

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

// template <typename T>
// bool operator==(const my_vector<T>& a, const my_vector<T>& b) {
//     // TODO: размеры равны и все элементы равны
// }

// template <typename T>
// bool operator!=(const my_vector<T>& a, const my_vector<T>& b) {
//     return !(a == b);
// }
