#include <iostream>
#include <vector>
#include <utility>

template <typename T>
class my_vector {
private:
    size_t capacity_ = 0;
    size_t size_ = 0;
    T* buffer_ = nullptr;

public:
    class my_iterator {
    private:
        T* ptr_;
    public:
        my_iterator() = default;
        my_iterator(T* ptr) : ptr_(ptr) {}
        my_iterator begin() {
            return my_iterator(buffer_);
        }
    };

    
};

class Struct {
private:
    int x_;
public:
    Struct(int x) : x_(x) {
        std::cout << "S(i x)" << std::endl;
    }
    Struct(Struct const& other) : x_{ other.x_ } {
        std::cout << "S(S c& o)" << std::endl;
    }
    Struct(Struct&& other) noexcept : x_{ std::move(other.x_) } {
        std::cout << "S(S&& o)" << std::endl;
    }
    ~Struct() {
        std::cout << "~S()" << std::endl;
    }
    int get_x() const {
        return x_;
    }
};

int main() {
    std::vector<std::vector<int>> vec = {};
    vec.push_back({ 0, 1 });
    vec.emplace_back(std::vector<int>{1, 2});

    std::cout << vec[0][0] << vec[0][1] << std::endl;
    std::cout << vec[1][0] << vec[1][1] << std::endl;

    std::vector<Struct> vec_s = {};
    Struct x0 = 0, x1 = 1;
    vec_s.push_back(x0);
    vec_s.emplace_back(x1);

    for (auto it = vec_s.begin(); it != vec_s.end(); ++it) {
        it->get_x();
    }
    for (auto it = vec_s.rbegin(); it != vec_s.rend(); ++it) {
        it->get_x();
    }
    my_vector<float> vector_ = {};
    my_vector<float>::my_iterator iterator_ = {};
    iterator_.begin();
    return 0;
}
