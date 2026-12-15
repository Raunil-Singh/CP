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
    int n, m;
    cin >> n >> m;
    vi a(n); inp(a);
    vi cnt(m);
    for(auto x : a) cnt[x]++;
    vector<int> pos(m);
    int mvs = 0;
    for(int i = m-1 ; i>0 ; i--) {
        mvs += i*cnt[i];
    }
    int prev_m = mvs;
    pos[0] = mvs % m;
    for(int i = m-1 ; i>0 ; i--) {
        mvs = prev_m + (n - cnt[(i+1)%m]) - m*cnt[i] + cnt[(i+1)%m];
        pos[i] = (i + mvs) % m;
        prev_m = mvs;
    }
    int ans = 0;

    int left = n;
    for(int i = 2 ; i<=n ; i++) {
        if(m % i == 0) left = n-i;
    }

    for(int p : pos) {
        // cout << p << " ";
        ans = max(ans, (n-left) * (m-1) + p * left);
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