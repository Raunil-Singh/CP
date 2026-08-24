#include <iostream>
#include <vector>
#include <climits>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> dp(n+1, INT_MAX);
    dp[0] = 0;
    for(int i = 1 ; i<=n ; i++) {
        int curr = i;
        while(curr) {
            int dig = curr % 10; curr/=10;
            if(dig == 0) continue;
            dp[i] = std::min(dp[i-dig] + 1, dp[i]);
        }
    }
    std::cout << dp[n] << "\n";
}