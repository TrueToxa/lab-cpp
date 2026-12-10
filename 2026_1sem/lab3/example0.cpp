#include <algorithm>
#include <iostream>
#include <list>
#include <vector>

using namespace std;

int main() {
    vector<int> vec = {1, 5, 7, 1, -3};
    sort(vec.begin(), vec.end(), [](int lhv, int rhv) {
        // int lhv_, rhv_;
        // lhv_ = lhv > 0 ? lhv : -lhv;
        // rhv_ = rhv > 0 ? rhv : -rhv;
        // return lhv_ < rhv_;
        return abs(lhv) < abs(rhv);
    });

    for (auto el : vec) {
        cout << el << ' ';
    }
    cout << endl;

    list<int> my_list = {1, 6, -3, 0, 5, -2};
    // NOTE: sort is impossible for bidirectional_iterator
    //
    // sort(my_list.begin(), my_list.end());
    cout << "Try to find -2 in my_list: "
         << *find(my_list.begin(), my_list.end(), -2) << endl;

    cout << "Try to find -4 in my_list: "
         << (find(my_list.begin(), my_list.end(), -4) == my_list.end()) << endl;

    vector<int> vec2 = {};
    vec2.reserve(2 * vec.size());  // FIXME
    copy(vec.begin(), --vec.end(), vec2.begin());
    cout << vec2[0] << ' ' << vec2[1] << ' ' << ' ' << vec2[2] << ' ';
    for (auto idx = 0; idx != vec2.size(); ++idx) {
        cout << vec2[idx] << ' ';
    }
    cout << endl;
    for (std::vector<int>::iterator it = vec2.begin(); it != vec2.end(); ++it) {
        cout << *it << ' ';
    }
    cout << endl;

    return 0;
}