#include <iostream>
#include <functional>

class MyLambda {
    int external0;
public:
    MyLambda(int var) : external0{var} {
    }
    bool operator()() {
        std::cout << "My custom lambda" << std::endl;
        return true;
    }
};

int main() {
    MyLambda f = MyLambda(10);
    f();
    int external_var = 10, y = 5;
    auto my_first_lambda = [&external_var](int& x) {
        x*=2;
        return ++external_var; 
    };
    auto x = my_first_lambda(y);
    std::cout << x << " " << y << std::endl;

    auto my_second_lambda = [&](int& x) {
        external_var *= 2;
        return x;
        };
    my_second_lambda(x);
    std::cout << external_var << std::endl;

    auto my_third_lambda = [=](int& x) {
        return x;
        };
    my_third_lambda(x);
    std::cout << external_var << std::endl;
    std::function<int(int&)> my_forth_lambda = [=](int& x){return x; };
    return 0;
}