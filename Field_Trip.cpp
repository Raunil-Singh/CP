#include <iostream>
#include <iomanip>
#include <vector>


int main() {
    std::vector<std::vector<double>> c(1001, std::vector<double>(1001));
    c[0][0] = 1.0;
    for(int i = 1 ; i<=1000 ; i++) {
        c[i][0] = 1.0;
        for(int j = 1 ; j<=1000 ; j++) {
            c[i][j] = c[i-1][j-1] + c[i-1][j];
        }
    }

    int t;
    std::cin >> t;

    while(t--) {
        int s, n, m, k;
        std::cin >> s >> n >> m >> k;

        double numerator = 0.0;
        for(int i = k ; i <= std::min(m-1, n-1) ; i++) {
            numerator += c[m-1][i] * c[s-m][n-1-i];
        }

        std::cout << std::setprecision(20) << numerator / c[s-1][n-1] << "\n";
    }
}