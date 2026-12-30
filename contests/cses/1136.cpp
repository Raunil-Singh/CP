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

    vvi adj(n+1);
    for(int i = 1 ; i<n ; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    int lvls = 21;
    vvi anc(lvls, vi(n+1));

    vi depth(n+1);

    auto dfs = [&](auto && self, int prev, int curr, int d) -> void {
        anc[0][curr] = prev;
        depth[curr] = d;
        for(int next : adj[curr]) {
            if(next == prev) continue;
            self(self, curr, next, d+1);
        }
    }; dfs(dfs, 0, 1, 1);

    for(int lvl = 1 ; lvl < lvls ; lvl++) {
        for(int i = 1 ; i<=n ; i++) anc[lvl][i] = anc[lvl-1][anc[lvl-1][i]];
    }

    auto get_lca = [&](int a, int b) -> int {
        if(depth[a] < depth[b]) swap(a, b);
        int d = depth[a] - depth[b];
        for(int i = 0 ; i<lvls ; i++) {
            if(d & (1LL<<i)) {
                a = anc[i][a];
            }
        }

        if(a == b) return a;

        for(int i = lvls - 1 ; i>=0 ; i--) {
            if(anc[i][a] == anc[i][b]) continue;
            a = anc[i][a];
            b = anc[i][b];
        }
        return anc[0][a];
    };

    vi cnt(n+1);

    for(int i = 0 ; i<q ; i++) {
        int a, b;
        cin >> a >> b;
        cnt[a]++;
        cnt[b]++;
        int lca = get_lca(a, b);
        cnt[lca]--;
        cnt[anc[0][lca]]--;
    }

    auto dfs2 = [&](auto && self, int prev, int curr) -> void {
        for(int next : adj[curr]) {
            if(next == prev) continue;
            self(self, curr, next);
            cnt[curr] += cnt[next];
        }
    };

    dfs2(dfs2, 0, 1);

    for(int i = 1 ; i<=n ; i++) cout << cnt[i] << " "; cout << '\n';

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