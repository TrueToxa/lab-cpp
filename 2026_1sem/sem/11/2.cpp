#include <array>
#include <map>
#include <string>
#include <list>
#include <forward_list>
#include <iostream>

int main() {
    std::array<int, 10> arr_;
    arr_[0] = 1;
    arr_[7] = 8;
    auto arr_b = arr_.begin();
    arr_b +2;

    std::map<int, std::string> map_;
    map_[1] = "1";
    map_[5] = "5";
    auto map_b = map_.begin();
    auto map_e = map_.end();
    auto map_rb = map_.rbegin();
    auto map_re = map_.rend();
    map_b++;
    --map_b;
    //map_b+2;
    for (auto pair : map_) {
        std::cout << pair.first << ' ' << pair.second << std::endl;
    }
}