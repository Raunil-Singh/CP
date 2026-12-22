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
    int n, q;
    cin >> n >> q;

    int MXLVL = 30;

    vvi par(MXLVL, vi(n+1));
    for(int i = 1 ; i<=n ; i++) cin >> par[0][i];
    for(int lvl = 1 ; lvl < MXLVL ; lvl++) 
        for(int i = 1 ; i<=n ; i++)
            par[lvl][i] = par[lvl-1][par[lvl-1][i]];
    
    while(q--) {
        int x, k;
        cin >> x >> k;
        for(int i = MXLVL-1 ; i>=0 ; i--) {
            if(k & (1LL<<i)) x = par[i][x];
        }
        cout << x << '\n';
    }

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
    // cin >> t; // Update me!
    for(int i{1} ; i<=t ; i++)
        solve(i);

    return 0;
}