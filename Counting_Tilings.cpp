#include <iostream>
#include <vector>

constexpr int MOD = 1'000'000'007;

int dfs(int curr, int offset, const std::vector<int> &dp, int n) {
    int sum = dp[curr];
    for(int i = offset ; i<n ; i++) {
        if(((curr>>i) & 3) != 3) continue;
        sum = (sum + dfs(curr ^ (3<<i), i+2, dp, n)) % MOD;
    }
    return sum;
}

int main() {
    int n, m;
    std::cin >> n >> m;

    int mask_count = 1<<n;

    std::vector<std::vector<int>> dp(m+1, std::vector<int>(mask_count, 0));
    
    dp[0][0] = 1;

    for(int lvl = 1 ; lvl <= m ; lvl++) {
        for(int mask = 0 ; mask < mask_count ; mask++) {
           dp[lvl][mask] = dfs((mask_count-1)^mask, 0, dp[lvl-1], n);
        }
    }

    std::cout << dp[m][0] << "\n";
}