#include <algorithm>
#include <iostream>
#include "my_vector.hpp"
// #include "my_iterator.hpp"

int main() {
    my_vector<int> a{ 1, 2, 3 }; //нету конструктора для такого в базовом шаблоне, добавим через args
    my_vector<int> b;
    b.push_back(10);
    b.push_back(20);
    b.push_back(30);

    std::cout << a << '\n';               // [1 2 3]
    std::cout << b << '\n';               // [10 20]
    std::cout << my_vector<int>{} << '\n';   // []

    try {
        std::cout << b.at(2) << std::endl;
        std::cout << b.at(4) << std::endl;
    } catch (std::out_of_range& exc) {
        std::cout << "Out_of_range: " << exc.what() << std::endl;
    }

    std::sort(a.begin(), a.end());        // random_access_iterator_tag
    auto p = std::find(a.begin(), a.end(), 2);
    std::ptrdiff_t d = a.end() - a.begin();   // O(1)

    // const-correctness:
    const my_vector<int>& ca = a;
    auto cit = ca.begin();                // const_iterator
    // *cit = 5;                          // ОШИБКА компиляции
}
