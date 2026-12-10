#include <any>
#include <variant>
#include <iostream>
#include <utility>

struct A {
    int operator()() {
        return 111;
    }
};
struct B {
    int operator()() {
        return 222;
    }
};
struct C {
    int operator()() {
        return 333;
    }
};

int main() {
    std::variant<A, B, C> my_variant = B();

    std::any my_any;
    if (my_any.has_value()) {
        std::cout << "my_any is not empty" << std::endl;
    } else {
        std::cout << "my_any is empty" << std::endl;
    }
    int proxy;
    // std::cin >> proxy;
    my_any = proxy;
    try{
        std::cout << std::get<B>(my_variant) << std::endl;
    } catch (std::bad_variant_access& exc) {
        std::cout << exc.what() << std::endl;
    }
    std::pair<int, float> my_pair = {1, 324.132356};
    std::cout <<  std::get<1>(my_pair) << std::endl;
    std::cout << my_pair.first << " " << my_pair.second << std::endl;
    return 0;
}