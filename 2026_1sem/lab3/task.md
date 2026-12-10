# Реализация класса вектор с собственным итератором

Требуется реализовать класс `my_vector<T>`. Реализация должна

- Владеть буфером через `new[]`/`delete[]`;
- Корректно работать при копировании, перемещении и присваивании;
- Предоставлять итераторы (указатели `T*`) для `range-based for` и алгоритмов STL;
- В рамках вектора должен быть реализован класс для создания итераторов `my_iterator<T, IsConst>` по вектору:
  - Поддерживается модификатор `const` для создания константных итераторов, передается как `true`/`false` через шаблонный параметр `IsConst`

Ограничения:

- Класс реализуется только с использованием сырых указателей и ручного управления памятью.
- Для копирования элементов использовать `std::copy`/`std::move` (копирующие/перемещающие конструкторы `T` должны вызываться корректно).
- Базовая гарантия исключений (нет утечек, нет двойного `delete`).

## Шаблон для реализации

###  Заготовка для класса вектор

```cpp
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

    using value_type      = T;
    using size_type       = std::size_t;
    using iterator        = my_iterator<false>;
    using const_iterator  = my_iterator<true>;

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
        // TODO: деструктор
    }

    my_vector& operator=(const my_vector& other) {
        // TODO: оператор копирования
    }

    my_vector& operator=(my_vector&& other) noexcept {
        // TODO: оператор перемещения
    }

    T&       operator[](size_type i)       noexcept;
    const T& operator[](size_type i) const noexcept;

    T& at(size_type i) {
        // TODO: проверить i < size_, иначе throw std::out_of_range
    }
    const T& at(size_type i) const {
        // TODO
        return data_[i];
    }

    T&       front()       noexcept;
    const T& front() const noexcept;
    T&       back()        noexcept;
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
    T*        data_     = nullptr;
    size_type size_     = 0;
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
```

### Заготовка для итератора

```cpp
#pragma once

#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <utility>

template <bool IsConst>
class my_iterator {
public:
    using iterator_category = std::random_access_iterator_tag;
    using value_type        = T;
    using difference_type   = std::ptrdiff_t;
    using pointer           = std::conditional_t<IsConst, const T*, T*>;
    using reference         = std::conditional_t<IsConst, const T&, T&>;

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
```

### Шаблоны для проверки

```cpp
#include <algorithm>
#include <iostream>

int main() {
    my_vector<int> a{1, 2, 3};
    my_vector<int> b;
    b.push_back(10);
    b.push_back(20);

    std::cout << a << '\n';               // [1 2 3]
    std::cout << b << '\n';               // [10 20]
    std::cout << my_vector<int>{} << '\n';   // []

    std::sort(a.begin(), a.end());        // random_access_iterator_tag
    auto p = std::find(a.begin(), a.end(), 2);
    std::ptrdiff_t d = a.end() - a.begin();   // O(1)

    // const-correctness:
    const my_vector<int>& ca = a;
    auto cit = ca.begin();                // const_iterator
    // *cit = 5;                          // ОШИБКА компиляции
}
```
