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
    int n;
    cin >> n;
    vi h(n+1, -inf);
    for(int i = 1 ; i<=n ; i++) cin >> h[i];
    h[0] = h[2];
    vvi dp(n+1, vi(2));
    dp[1][1] = dp[0][1] = inf;
    for(int i = 2 ; i<=n ; i++) {
        dp[i][0] = min(dp[i-1][0] + abs(h[i] - h[i-1]), 
                        dp[i-1][1] + abs(h[i] - h[i-2]));
        dp[i][1] = abs(h[i] - h[i-1]) + min(dp[i-2][0] + abs(h[i] - h[i-2]), 
                        (i>=3 ? dp[i-2][1] + abs(h[i] - h[i-3]) : inf));
    }
    cout << min(dp[n][0], dp[n][1]) << "\n";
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