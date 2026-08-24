#include <climits>
#include <iostream>
#include <vector>
#include <functional>

#define int long long

int32_t main() {
    int n;
    std::cin >> n;
    std::vector<int> v(n);
    for(int &x : v) std::cin >> x;

    std::vector<std::vector<int>> dp(n, std::vector<int>(n, LLONG_MIN/100000));

    for(int i = 0 ; i<n ; i++) dp[i][i] = v[i];
    
    std::vector<int> sum = v;
    for(int i = 1 ; i<n ; i++) sum[i] += sum[i-1];

    std::function<int(int, int)> summation = [&sum](int l, int r) -> int {
        if(l == 0) return sum[r];
        else return sum[r] - sum[l-1];
    };
    
    for(int win = 2 ; win <= n ; win++) {
        for(int i = 0 ; i+win-1 < n ; i++) {
            dp[i][i+win-1] = std::max(v[i] + summation(i+1, i+win-1) - dp[i+1][i+win-1], v[i+win-1] + summation(i, i+win-2) - dp[i][i+win-2]);
        }
    }

    std::cout << dp[0][n-1] << "\n";
}