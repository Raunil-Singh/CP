#include <iomanip>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for(int &x : a) std::cin >> x;

    int sum = std::accumulate(a.begin(), a.end(), 0);

    std::vector<std::vector<std::vector<double>>> dp(n+1, 
        std::vector<std::vector<double>>(n+1, 
        std::vector<double>(n+1)));

    
    std::vector<int> cnt(3);
    for(int num : a) cnt[num-1]++;
    
    for(int k = 0 ; k<=n ; k++) {
        for(int j = 0 ; j+k<=n ; j++) {
            for(int i = 0 ; i+j+k<=n ; i++) {
                if(i+j+k == 0) continue;
                double curr = n;
                if(i) curr += i*dp[i-1][j][k];
                if(j) curr += j*dp[i+1][j-1][k];
                if(k) curr += k*dp[i][j+1][k-1];
                dp[i][j][k] = curr / static_cast<double>(i+j+k);
            }
        }
    }


    std::cout << std::setprecision(20) << dp[cnt[0]][cnt[1]][cnt[2]] << "\n";
}