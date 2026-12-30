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
    vvi adj(n+1);
    for(int i = 1 ; i<n ; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    int ans = 0;
    int d1 = 1, d2 = 1;
    vi len(n+1);
    vi end(n+1);
    auto dfs = [&](auto &&self, int prev, int curr) -> void {
        int l1 = 0, l2 = 0;
        int e1 = curr, e2 = curr;
        for(int next : adj[curr]) {
            if(next == prev) continue;
            self(self, curr, next);
            int temp = len[next] + 1;
            int e = end[next];
            if(temp > l1) {
                swap(temp, l1);
                swap(e, e1);
            }
            if(temp > l2) {
                swap(temp, l2);
                swap(e, e2);
            }
        }
        if(l1 + l2 > ans) {
            ans = l1 + l2;
            d1 = e1;
            d2 = e2;
        }
        len[curr] = l1;
        end[curr] = e1;
    };
    dfs(dfs, 0, 1);

    vi dist(n+1);
    dist[0] = -1;
    auto dfs2 = [&](auto&&self, int prev, int curr, int val) -> void {
        dist[curr] = max(dist[curr], val);
        for(int next : adj[curr]) {
            if(prev == next) continue;
            self(self, curr, next, val+1);
        }
    };
    dfs2(dfs2, 0, d1, 0);
    dfs2(dfs2, 0, d2, 0);
    for(int i = 1 ; i<=n ; i++) cout << dist[i] << " "; cout << '\n';
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    // cout << fixed;
    // cout << scientific;
    cout << setprecision(10);

    preprocessing();

    int t{1};
    // cin >> t; // Update me!
    for(int i{1} ; i<=t ; i++)
        solve(i);

    return 0;
}