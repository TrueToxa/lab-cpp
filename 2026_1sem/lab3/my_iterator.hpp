#pragma once

#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <utility>

template <bool IsConst>
class my_iterator {
public:
    using iterator_category = std::random_access_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = std::conditional_t<IsConst, const T*, T*>;
    using reference = std::conditional_t<IsConst, const T&, T&>;

    my_iterator() noexcept : ptr_(nullptr) {}
    explicit my_iterator(pointer p) noexcept : ptr_(p) {}

    template <bool B = IsConst, typename = std::enable_if_t<B>>
    my_iterator(const my_iterator<false>& other) noexcept : ptr_(other.base()) {}

    reference operator*()  const noexcept;
    pointer   operator->() const noexcept;
    reference operator[](difference_type n) const noexcept;

    my_iterator& operator++()    noexcept;
    my_iterator  operator++(int) noexcept;
    my_iterator& operator--()    noexcept;
    my_iterator  operator--(int) noexcept;

    my_iterator& operator+=(difference_type n) noexcept;
    my_iterator& operator-=(difference_type n) noexcept;

    my_iterator operator+(difference_type n) const noexcept;
    my_iterator operator-(difference_type n) const noexcept;
    difference_type operator-(const my_iterator& o) const noexcept;

    friend my_iterator operator+(difference_type n, my_iterator it) noexcept;

    bool operator==(const my_iterator& o) const noexcept;
    bool operator!=(const my_iterator& o) const noexcept;
    bool operator< (const my_iterator& o) const noexcept;
    bool operator> (const my_iterator& o) const noexcept;
    bool operator<=(const my_iterator& o) const noexcept;
    bool operator>=(const my_iterator& o) const noexcept;

    pointer base() const noexcept { return ptr_; }

private:
    pointer ptr_;
};
