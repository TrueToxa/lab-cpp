//cpp iterator table
#include <algorithm>
#include <iostream>
#include <vector>
#include <list>

using namespace std;

int main() {
    vector<int> vec = {1, 5, 7, 1, -3};
    // sort(vec.cbegin(), vec.cend());
    // sort(vec.end(), vec.begin());
    sort(vec.begin(), vec.end());    
    sort(vec.rbegin(), vec.rend());
    sort(vec.rbegin(), vec.rend(),
        // [](int lhv, int rhv){return lhv>rhv;}
        [](int lhv, int rhv) {
            // int lhv_, rhv_;
            // lhv_ = lhv > 0 ? lhv : -lhv;
            // rhv_ = rhv > 0 ? rhv : -rhv;
            // return lhv_<rhv_;
            return abs(lhv)<abs(rhv);
        }
        );
    for (auto el : vec){
        cout << el << " ";
    }
    cout << endl;

    list<int> my_list = {1, 6, -3, 0, 5, -2};
    // NOTE sort is impossible for bidiractional iterator
    // sort(my_list.begin(), my_list.end());
    // for (auto el : my_list) {
    //     cout << el << " ";
    // }
    vector<int> vec2 = {};
    vec2.reserve(vec.size());
    copy(my_list.begin(), my_list.end(), vec2.begin());
    for (auto el : vec2) {
        cout << el << " ";
    }
    cout << "***";
    return 0;
}