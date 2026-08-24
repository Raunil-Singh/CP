#include <iostream>
#include <numeric>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> coins(n);
    for(auto &x : coins) std::cin >> x;

    int sum = std::accumulate(coins.begin(), coins.end(), 0);

    std::vector<bool> dp(sum+1);
    dp[0] = true;

    for(int coin : coins) {
        for(int i = sum ; i-coin >= 0 ; i--) dp[i] = (dp[i] || dp[i-coin]);
    }

    int cnt = 0;
    for(int i = 1 ; i<=sum ; i++) cnt += dp[i];

    std::cout << cnt << "\n";
    for(int i = 1 ; i<=sum ; i++) if(dp[i]) std::cout << i << " ";
    std::cout << std::endl;
}