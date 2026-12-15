#include <bits/stdc++.h>
using namespace std;

#define inp(x) for(auto &loop_variable_temporary : x) cin >> loop_variable_temporary;
#define int long long // upto 9.2 * (10^18)
#define vi vector<int>
#define vpii vector<pair<int, int>>
#define vvpii vector<vector<pair<int, int>>>
#define pii pair<int, int>
#define vvi vector<vector<int>>
#define all(x) x.begin(), x.end()

mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

const long double eps = 1e-12;
constexpr int MOD = 998244353;
constexpr int inf = 1LL<<60;

void preprocessing() {
}

void solve(int tc_no) {
    int a, b;
    cin >> a >> b;

    if(a > b) swap(a, b);

    int ans = b+1;
    for(int i = 1 ; i*i <= a ; i++) {
        if((a) % i != 0) continue;
        if(gcd(i, b) != i) ans = min(ans, i);
        if(gcd(a/i, b) != a/i) ans = min(ans, a/i);
    }
    for(int i = 1 ; i*i <= b ; i++) {
        if((b) % i != 0) continue;
        if(gcd(i, a) != i) ans = min(ans, i);
        if(gcd(b/i, a) != b/i) ans = min(ans, b/i);
    }
    cout << (ans == b+1 ? -1 : ans) << "\n";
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