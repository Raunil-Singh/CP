#include <iostream>
#include <vector>

void solve() {
    int n;
    std::cin >> n;
    std::vector<int> v(n);
    for(auto &x : v) std::cin >> x;
}

int main() {
    int t;
    std::cin >> t;
    while(t--) solve();
    return 0;
}