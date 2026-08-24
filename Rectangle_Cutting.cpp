#include <iostream>
#include <vector>

int main() {
    int a, b;
    std::cin >> a >> b;
    std::vector<std::vector<int>> dp(a+1, std::vector<int>(b+1, (a+1)*(b+1)));

    for(int i = 0 ; i<=std::min(a, b) ; i++) {
        dp[i][i] = 0;
    }

    for(int i = 0 ; i<=a ; i++) dp[i][0] = 0;
    for(int i = 0 ; i<=b ; i++) dp[0][i] = 0;

    for(int i = 1 ; i<=a ; i++) {
        for(int j = 1 ; j<=b ; j++) {
            int ans = dp[i][j];
            for(int k = 0 ; k<=i ; k++) ans = std::min(ans, dp[k][j] + dp[i-k][j] + 1);
            for(int k = 0 ; k<=j ; k++) ans = std::min(ans, dp[i][k] + dp[i][j-k] + 1);
            dp[i][j] = ans;
        }
    }

    std::cout << dp[a][b] << "\n";
}