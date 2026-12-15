#include <bits/stdc++.h>
using namespace std;

#define inp(x) for(auto &loop_variable_temporary : x) cin >> loop_variable_temporary;
#define int long long // upto 9.2 * (10^18)
#define vi vector<int>
#define vpii vector<pair<int, int>>
#define pii pair<int, int>
#define vvi vector<vector<int>>
#define all(x) x.begin(), x.end()

mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

const long double eps = 1e-12;
constexpr int MOD = 998244353;

int inv_for_nCr(int a, int m) { // m = MOD
    return a <= 1 ? a : m - (long long)(m/a) * inv_for_nCr(m % a, m) % m;
}

vector<int> factorial;
vector<int> inverse_factorial;

void precompute_for_nCr(int x) // call this to get precompute
{
    factorial.resize(x+1);
    inverse_factorial.resize(x+1);

    factorial[0] = 1;
    inverse_factorial[0] = inv_for_nCr(1, MOD);
    for(int i = 1 ; i<=x ; i++)
    {
        factorial[i] = (factorial[i-1]*i) % MOD;
        inverse_factorial[i] = (inverse_factorial[i-1]*inv_for_nCr(i, MOD)) % MOD;
    }
}

int nCr(int n, int r)
{
    return (factorial[n] * ((inverse_factorial[r]*inverse_factorial[n-r]) % MOD)) % MOD;
}

void preprocessing() {
    precompute_for_nCr(1'000'000);
}

void solve(int tc_no) {
    int n;
    cin >> n;
    map<int, int> mpp;
    int ways = 1;
    for(int i = 0 ; i<n ; i++) {
        int x; cin >> x;
        mpp[x]++;
    }
    int ans = 0;
    for(auto [_, y] : mpp) {
        ways = (ways * inverse_factorial[y]) % MOD;
    }
    for(auto [_, k] : mpp) {
        int curr = (factorial[n-k] * factorial[k]) % MOD;

        for(int t = 1 ; t <= n-k+1 && t <= k ; t++) {
            int addi = (t * nCr(k-1, k-t)) % MOD;
            (addi *= nCr(n-k+1, t)) %= MOD;
            (ans += (curr * addi) % MOD) %= MOD;
        }

        // (ans += curr) %= MOD;
    }
    cout << ans << "\n";
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    // cout << fixed;
    cout << setprecision(10);

    preprocessing();

    int t{1};
    cin >> t; // Update me!
    for(int i{1} ; i<=t ; i++)
        solve(i);

    return 0;
}