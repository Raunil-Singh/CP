#include <bits/stdc++.h>
#include <climits>
#include <cstdint>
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

uint64_t splitmix64(uint64_t x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

void preprocessing() {
}

void solve(int tc_no) {
    int n, m;
    
    cin >> n >> m;

    vector<uint64_t> vals(m+1);

    uint64_t seed = chrono::steady_clock::now().time_since_epoch().count();

    for (int i = 0; i <= m; i++)
        vals[i] = splitmix64(seed + i);

    // for(auto x : vals) cout << x << " "; cout << "**\n";

    vector<uint64_t> num_xor; num_xor.reserve(n);
    vector<uint64_t> t; t.reserve(n*m);

    int ans = 0;
    while(n--) {
        uint64_t x = vals[0];
        string s; cin >> s;
        for(int i = 0 ; i<m ; i++) if(s[i] == '1') x ^= vals[i+1];
        num_xor.push_back(x);
        uint64_t run = x;
        for(int i = 0 ; i<=m ; i++) {
            run ^= vals[i];
            // cout << run << " "; cout << " ";
            t.push_back(run);
        }
        // cout << s << "\n";
    }

    sort(all(t));
    uint64_t prev = ULLONG_MAX;
    int cnt = 0;
    for(auto x : t) {
        if(prev != x) {
            prev = x;
            cnt = 1;
        } else cnt++;
        ans += (cnt - 1);
    }
    sort(all(num_xor));
    prev = ULLONG_MAX;
    cnt = 0;
    for(auto x : num_xor) {
        if(prev != x) {
            prev = x;
            cnt = 1;
        } else cnt++;
        ans -= (cnt-1) * (m+1);
        // cout << x << "\n";
    }
    // cout << "\n";

    cout << ans/2 << "\n";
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