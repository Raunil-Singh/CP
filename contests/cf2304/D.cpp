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
    int n, k;
    cin >> n >> k;
    string s;
    cin >> s;
    // cout << s << "\n";
    vi suff(n+1);
    for(int i = n-1 ; i>0 ; i--) {
        suff[i] = suff[i+1];
        if(s[i] == 'l') suff[i] = 1;
    }
    vi pref(n);
    int prev = 0;
    for(int i = 0 ; i<n ; i++) {
        if(s[i] == 'o') prev++;
        pref[i] = prev;
    }
    // for(int x : pref) cout << x << " "; cout << "\n";
    int ans = 0;
    for(int i = 1 ; i<n-1 ; i++) {
        int ops = 0;
        if(s[i] != 'w') ops++;
        if(suff[i+1] != 1) ops++;
        if(ops > k) continue;
        ans = max(ans, min(i - pref[i-1], k - ops) + pref[i-1] + 2);
        if(ans < 3) ans = 0;
        // cout << "("<< i << "," << ans << ") ";
        // cout << pref[i] << " ";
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