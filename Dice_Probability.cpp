#include <iomanip>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
    int n, a, b;
    std::cin >> n >> a >> b;
    std::vector<double> prev(6*n + 1), curr(6*n + 1);
    prev[0] = 1L;
    for(int i = 1 ; i<=n ; i++) {
        for(double &x : curr) x = 0.0;
        for(int pos = i ; pos<=6*i ; pos++) {
            for(int num = 1 ; num<=6 ; num++) {
                if(pos - num < 0) break;
                curr[pos] += prev[pos - num]/6.0;
            }
        }
        swap(prev, curr);
    }

    double ans = std::accumulate(prev.begin() + a, prev.begin() + b + 1, 0.0);
    std::cout << std::fixed << std::setprecision(6) << ans << "\n";
}