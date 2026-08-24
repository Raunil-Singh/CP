#include <iostream>

constexpr long long MOD = 998244353;

int inv(int a, int m = MOD) { // m = MOD
    return a <= 1 ? a : m - (long long)(m/a) * inv(m % a, m) % m;
}

void solve() {
    long long n;
    std::cin >> n;

    long long ans = n * ((n+1) * (n+1) % MOD) % MOD;
    ans = (ans * inv(4)) % MOD;

    std::cout << ans << "\n";
}

int main() {
    int t;
    std::cin >> t;
    while(t--) solve();
    return 0;
}