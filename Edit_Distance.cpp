#include <algorithm>
#include <iostream>
#include <vector>
#include <string>

int main() {
    std::string a, b;
    std::cin >> a >> b;

    int n = a.length(), m = b.length();
    std::vector<std::vector<int>> dp(n+1, std::vector<int>(m+1, n+m+n+m));
    
    for(int i = 0 ; i<=n ; i++) dp[i][0] = i;
    for(int i = 0 ; i<=m ; i++) dp[0][i] = i;

    for(int i = 1 ; i<=n ; i++) {
        for(int  j = 1 ; j<=m ; j++) {
            int del = (a[i-1] != b[j-1]);
            dp[i][j] = std::min(dp[i][j], dp[i-1][j-1] + del);
            dp[i][j] = std::min(dp[i][j], dp[i-1][ j ] + 1);
            dp[i][j] = std::min(dp[i][j], dp[ i ][j-1] + 1);
            // std::cout << dp[i][j] << " ";
        }
        // std::cout << "\n";
    }

    std::cout << dp[n][m] << "\n";
    
}