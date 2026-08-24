#include <iostream>

int main() {
    int t;
    std::cin >> t;
    while(t--) {
        long long x1, y1, x2, y2;
        std::cin >> x1 >> y1 >> x2 >> y2;
        
        std::cout << std::abs(x1 - x2) * std::abs(y1 - y2) + 1 << "\n";
    }
}