#include <iostream>
#include <vector>

int main() {
    int n, m;
    std::cin >> n >> m;

    std::vector<int> curr(m+2, 1), next(m+2, 1);
    for(int i = 1 ; i<=n ; i++) {
        swap(next, curr);
        int x; std::cin >> x;
        if(x != 0) {
            for(int j = 0 ; j<curr.size() ; j++) {
                if(j != x) curr[j] = 0;
            }
        }
        for(int &num : next) num = 0;
        for(int j = 1 ; j<=m ; j++) {
            next[j-1] = (next[j-1] + curr[j]) % 1'000'000'007;
            next[j  ] = (next[j  ] + curr[j]) % 1'000'000'007;
            next[j+1] = (next[j+1] + curr[j]) % 1'000'000'007;
        }
    }

    int ans = 0;
    for(int i = 1 ; i<=m ; i++) ans = (ans + curr[i]) % 1'000'000'007;

    std::cout << ans << "\n";
}