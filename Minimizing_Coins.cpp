#include <climits>
#include <iostream>
#include <vector>

int main() {
    int n, x;
    std::cin >> n >> x;
    std::vector<int> coins(n), dp(x+1, INT_MAX);
    for(auto &t : coins) std::cin >> t;
    dp[0] = 0;
    for(int tar = 1 ; tar <= x ; tar++) {
        for(auto coin : coins) {
            if(tar - coin < 0 || dp[tar-coin] == INT_MAX) continue;
            dp[tar] = std::min(dp[tar-coin] + 1, dp[tar]);
        }
    }
    if(dp.back() == INT_MAX) std::cout << "-1\n";
    else std::cout << dp.back() << "\n";
}