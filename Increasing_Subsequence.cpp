#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> v(n);
    for(int &x : v) std::cin >> x;

    std::vector<int> lis;

    for(int x : v) {
        auto itr = std::lower_bound(lis.begin(), lis.end(), x);
        if(itr != lis.end()) {
            *itr = x;
        } else {
            lis.push_back(x);
        }
    }

    std::cout << lis.size() << "\n";

}