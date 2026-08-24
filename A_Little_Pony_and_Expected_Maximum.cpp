#include <iomanip>
#include <iostream>
#include <cmath>

int main() {
    int m, n;
    std::cin >> m >> n;
    double ans = m;

    for(int i = 1 ; i<m ; i++) {
        ans -= pow(static_cast<double>(i)/m, n);
    }

    std::cout << std::setprecision(20) << ans << "\n";
}