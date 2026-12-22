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
    vi v(n);
    map<int, int> mpp;
    for(auto &x : v) {
        int a, b; cin >> a >> b;
        x = a+b;
    }
    
    mpp[v[0]] = 10LL*n*n;
    for(int i = 1 ; i<n-1 ; i++) {
        if(v[i] >= v[n-1]) continue;
        // cout << v[i] << " => ";
        if(mpp[v[i]-1] > 0) { mpp[v[i]]++; mpp[v[i]-1]--; }
        if(mpp[v[i]-1] == 0) mpp.erase(v[i]-1);
        // for(auto [x, y] : mpp) cout << "(" << x << "," << y << ") ";
        // cout << "\n";
    }
    
    // cout << "Ans = " << " ";
    if(v[0]+1 >= v[n-1] || mpp[v[n-1]-1] > k) cout << max(0LL, v[n-1] - v[0]) << "\n";
    else cout << "-1\n";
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