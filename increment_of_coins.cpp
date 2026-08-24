#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    int a, b, c;
    std::cin >> a >> b >> c;
    std::vector<std::vector<std::vector<double>>> dp(101, 
        std::vector<std::vector<double>>(101, 
        std::vector<double>(101)));
    for(int i = 99 ; i>=0 ; i--) {
        for(int j = 99 ; j>=0 ; j--) {
            for(int k = 99 ; k>=0 ; k--) {
                double curr = 0;
                if(i+j+k == 0) continue;
                if(i) curr += i * dp[i+1][j][k];
                if(j) curr += j * dp[i][j+1][k];
                if(k) curr += k * dp[i][j][k+1];
                dp[i][j][k] = curr / static_cast<double>(i+j+k) + 1.0;
            }
        }
    }
    std::cout << std::setprecision(20) << dp[a][b][c] << "\n";
}