#include <algorithm>
#include <iostream>
#include <vector>
#include <climits>

int main() {
    int n, x;
    std::cin >> n >> x;
    std::vector<int> h(n), s(n), dp(x+1, INT_MIN);
    for(int &t : h) std::cin >> t;
    for(int &t : s) std::cin >> t;
    
    dp[0] = 0;
    for(int book = 0 ; book<n ; book++)
        for(int amt = x ; amt>=0 ; amt--) {
            if(amt - h[book] < 0) continue;
            dp[amt] = std::max(dp[amt], dp[amt-h[book]] + s[book]);
        }
    
    std::cout << *std::max_element(dp.begin(), dp.end()) << "\n"; 
}