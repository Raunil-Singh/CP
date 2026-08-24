#include <iostream>
#include <vector>

#define int long long

constexpr int MOD = 1'000'000'007;

int power(int a, int p) {
    if(p == 0) return 1;
    else if(p&1) return (a * power((a*a) % MOD, p/2)) % MOD;
    else return power((a*a) % MOD, p/2);
}

signed main() {
    int n;
    std::cin >> n;

    int summation = n*(n+1)/2;

    if(summation&1) {
        std::cout << "0\n";
        return 0;
    }

    std::vector<int> sum(summation/2 + 1);

    sum[0] = 1;

    for(int curr = 1 ; curr <= n ; curr++) {
        for(int pos = summation/2 ; pos-curr >= 0 ; pos--) {
            sum[pos] = (sum[pos] + sum[pos-curr]) % MOD;
        }
    }

    std::cout << (sum[summation/2] * power(2, MOD-2)) % MOD << "\n";

}