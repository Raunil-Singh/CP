
#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    
    int n, m;
    std::cin >> n >> m;
    
    std::vector<int> a(n), b(m);
    for(int &x : a) std::cin >> x;
    for(int &x : b) std::cin >> x;
    
    std::vector<std::vector<int>> dp(n+1, std::vector<int>(m+1, 0));
    std::vector<std::vector<int>> dir(n+1, std::vector<int>(m+1, 0));
    

    for(int i = 1 ; i<=n ; i++) {
        for(int  j = 1 ; j<=m ; j++) {
            int del = (a[i-1] == b[j-1]);
            int curr = dp[i-1][j-1] + del; int cd = 1;

            if(dp[i-1][j] > curr) {
                curr = dp[i-1][j];
                cd = 2;
            }

            if(dp[i][j-1] > curr) {
                curr = dp[i][j-1];
                cd = 3;
            }

            dp[i][j] = curr;
            dir[i][j] = cd;

            // std::cout << dp[i][j] << " ";
        }
        // std::cout << "\n";
    }

    std::cout << dp[n][m] << "\n";
    std::vector<int>result;

    int i = n, j = m;
    while(i>0 && j>0) {
        switch(dir[i][j]) {
            case 1 : {
                if(a[i-1] == b[j-1]) result.push_back(a[i-1]);
                i--;
                j--;
            } break;
            case 2 : {
                i--;
            } break;
            case 3 : {
                j--;
            } break;
        }
    }

    while(!result.empty()) {
        std::cout << result.back() << " ";
        result.pop_back();
    }
    std::cout << "\n";
}