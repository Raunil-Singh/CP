#include <climits>
#include <iostream>
#include <vector>

int main() {
    int n, x;
    std::cin >> n >> x;
    std::vector<int> coins(n), dp(x+1, 0);
    for(auto &t : coins) std::cin >> t;
    dp[0] = 1;
    for(auto coin : coins) {
        for(int tar = 1 ; tar <= x ; tar++) {
            if(tar - coin < 0) continue;
            dp[tar] = (dp[tar] + dp[tar-coin]) % 1'000'000'007;
        }
    }
    std::cout << dp.back() << "\n";
}