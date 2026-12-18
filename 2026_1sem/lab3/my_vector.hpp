#pragma once

#include <cstddef>
#include <initializer_list>
#include <iterator>
#include <stdexcept>
#include <type_traits>
#include <utility>

#include <algorithm>

// #include "my_iterator.hpp"

template <typename T>
class my_vector {
public:
    template <bool IsConst>
    class my_iterator {
    public:
        /*
        1. Input iterator
        2. Output iterator
        3. Forward iterator
        4. Bidirectional iterator
        5. Random access iterator
        */
       
        using iterator_category = std::random_access_iterator_tag; /*ToDo для чего нужен?*/
        /*Сортировка требует доступа к любому элементу
        template< class RandomIt, class Compare >
            void sort( RandomIt first, RandomIt last, Compare comp );

        Type requirements
            -RandomIt must meet the requirements of LegacyRandomAccessIterator.
            -Compare must meet the requirements of Compare.
        */

        /* Далее реализованы по существу требования для random_acces итератора
        template< class I >
            concept random_access_iterator =
            std::bidirectional_iterator<I> &&
            std::derived_from</ITER_CONCEPT/<I>, std::random_access_iterator_tag > &&
            std::totally_ordered<I>&&
            std::sized_sentinel_for<I, I>&&
            requires(I i, const I j, const std::iter_difference_t<I> n) {
                { i += n } -> std::same_as<I&>;
                { j + n } -> std::same_as<I>;
                { n + j } -> std::same_as<I>;
                { i -= n } -> std::same_as<I&>;
                { j - n } -> std::same_as<I>;
                { j[n] } -> std::same_as<std::iter_reference_t<I>>;
                }; 
        */
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = std::conditional_t<IsConst, const T*, T*>;
        using reference = std::conditional_t<IsConst, const T&, T&>;

        my_iterator() noexcept : ptr_(nullptr) {}
        my_iterator(pointer p) noexcept : ptr_(p) {}

        // explicit my_iterator(pointer p) noexcept : ptr_(p) {}
        //explicit вызывает ошибку в функциях, возращающих const_- iterator
        //нужно явно их там попреобразовывать, но лень это все переписывать

        template <bool B = IsConst, typename = std::enable_if_t<B>>
        my_iterator(const my_iterator<false>& other) noexcept : ptr_(other.base()) {}

        reference operator*()  const noexcept {
            return *ptr_;
        }
        pointer   operator->() const noexcept {
            return ptr_;
        }
        reference operator[](difference_type n) const noexcept {
            return ptr_[n];
        }

        my_iterator& operator++()    noexcept {
            ++ptr_;
            return *this;
        }
        my_iterator  operator++(int) noexcept {
            my_iterator tmp(*this);
            ++ptr_;
            return tmp;
        }
        my_iterator& operator--()    noexcept {
            --ptr_;
            return *this;
        }
        my_iterator  operator--(int) noexcept {
            my_iterator tmp(*this);
            --ptr_;
            return tmp;
        }

        my_iterator& operator+=(difference_type n) noexcept {
            ptr_ += n;
            return *this;
        }
        my_iterator& operator-=(difference_type n) noexcept {
            ptr_ -= n;
            return *this;
        }

        my_iterator operator+(difference_type n) const noexcept {
            return my_iterator(ptr_+n);
        }
        my_iterator operator-(difference_type n) const noexcept {
            return my_iterator(ptr_ - n);
        }
        difference_type operator-(const my_iterator& o) const noexcept {
            return ptr_ - o.base();
        }

        friend my_iterator operator+(difference_type n, my_iterator it) noexcept{
            return my_iterator(it.ptr_ + n);
        }

        bool operator==(const my_iterator& o) const noexcept {
            return ptr_ == o.ptr_;
        }
        bool operator!=(const my_iterator& o) const noexcept {
            return !(ptr_ == o.ptr_);
        }
        bool operator< (const my_iterator& o) const noexcept {
            return ptr_ < o.ptr_;
        }

        bool operator> (const my_iterator& o) const noexcept {
            return !(ptr_ <= o.ptr_);
        }
        bool operator<=(const my_iterator& o) const noexcept {
            return ptr_ <= o.ptr_;
        }
        bool operator>=(const my_iterator& o) const noexcept {
            return !(ptr_ < o.ptr_);
        }

        pointer base() const noexcept { return ptr_; }

    private:
        pointer ptr_;
    };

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
    
    template <typename... Args>
    my_vector(Args&&... args) {
        reserve(sizeof...(Args));
        (push_back(std::forward<Args>(args)), ...);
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
    // const T& at(size_type i) const {
    //     my_iterator iter()
    //         if (i < size_) {
    //             return data_[i];
    //         }
    //         else {
    //             throw std::out_of_range("i>size_");
    //         }
    // }

    //ToDO: через итератор
    const T& at(size_type i) const {
        my_iterator iter = *this.begin();
        if (i < size_) {
            return iter[i]; // аналогично предыдущему?
            // return (iter+n)->front() 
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

    void reserve(size_type new_cap) {
        if (new_cap>capacity_) {
            T* tmp_ = new T[new_cap];
            for (size_type idx=0; idx<size_; idx++) {
                tmp_[idx] = data_[idx];
            }
            delete[] data_;
            data_ = tmp_;
            capacity_ = new_cap;
            // delete[] tmp_;
        }
    }
    void resize(size_type new_size) {
        if (new_size>size_) {
            reserve(new_size);
        }
        size_ = new_size;
    }
    void resize(size_type new_size, const T& value) {
        reserve(new_size);
        for (size_type idx = size_; idx < new_size; idx++) {
            data_[idx] = value;
        }
        size_ = new_size;
    }
    void clear() noexcept {
        size_ = 0;
    }

    void push_back(const T& value) {
        if (capacity_<=size_) {
            if (capacity_ !=0) {
                reserve(capacity_ * 2);
            } else {
                reserve(1);
            }
        }
        // resize(size_+1);
        // back() = value;
        data_[size_] = value;
        ++size_;
    }
    void push_back(T&& value) {
        if (capacity_ <= size_) {
            if (capacity_ != 0) {
                reserve(capacity_ * 2);
            }
            else {
                reserve(1);
            }
        }
        // resize(size_+1);
        // back() = value;
        data_[size_] = std::move(value);
        ++size_;
    }
    void pop_back() {
        if (size_>0) {
            --size_;
        }
    }
    // void swap(my_vector& other) noexcept;

    iterator       begin()        noexcept {
        return data_;
    }
    iterator       end()          noexcept {
        return data_+size_;
    }
    const_iterator begin()  const noexcept {
        return data_;
    }
    const_iterator end()    const noexcept {
        return data_+size_;
    }
    const_iterator cbegin() const noexcept {
        return data_;
    }
    const_iterator cend()   const noexcept {
        return data_+size_;
    }

private:
    T* data_ = nullptr;
    size_type size_ = 0;
    size_type capacity_ = 0;
};

template <typename T>
bool operator==(const my_vector<T>& a, const my_vector<T>& b) {
    //размеры равны и все элементы равны
    if (a.size() != b.size()) {
        return false;
    }
    for (typename my_vector<T>::size_type i = 0; i < a.size(); ++i) {
        if (a[i] != b[i]) {
            return false;
        }
    }
    return true;
}

template <typename T>
bool operator!=(const my_vector<T>& a, const my_vector<T>& b) {
    return !(a == b);
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const my_vector<T>& vec) {
    os << "my_vector: {";
    for (std::size_t idx = 0; idx < vec.size(); ++idx) {
        if (idx > 0) {
            os << ", ";
        }
        os << vec[idx];
    }
    os << "}";
    return os;
}