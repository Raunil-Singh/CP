#include <bits/stdc++.h>
#include <queue>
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
    int n, m, k;
    cin >> n >> m >> k;
    vvpii adj(n+1);
    for(int i = 0 ; i<m ; i++) {
        int a, b, w;
        cin >> a >> b >> w;
        adj[a].push_back({b, w});
    }
    vvi cst(n+1);
    priority_queue<pii, vpii, greater<>> pq;
    pq.push({0, 1});
    while(!pq.empty()) {
        auto [d, curr] = pq.top(); pq.pop();
        if(cst[curr].size() == k) continue;
        cst[curr].push_back(d);
        for(auto [next, w] : adj[curr]) {
            pq.push({w+d, next});
        }
    }
    // for(auto x : cst) {
    //     for(auto y : x) cout << y << " ";
    //     cout << "\n";
    // }
    // cout << "**\n";
    for(int x : cst[n]) cout << x << " "; cout << "\n";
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