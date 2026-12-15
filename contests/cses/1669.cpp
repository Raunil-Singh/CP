#include <bits/stdc++.h>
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

void preprocessing() {
}

void solve(int tc_no) {
    int n, m;
    cin >> n >> m;
    vvi adj(n+1);
    for(int i = 0 ; i<m ; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vi path;
    vi seen(n+1);
    function<bool(int, int)> dfs = [&](int prev, int curr) -> bool {
        path.push_back(curr);
        seen[curr] = true;
        for(int next : adj[curr]) {
            if(prev == next) continue;
            if(seen[next]) {
                path.push_back(next);
                return false;
            }
            if(!dfs(curr, next)) return false;
        }
        path.pop_back();
        return true;
    };
    for(int i = 1 ; i<=n ; i++) {
        if(seen[i]) continue;
        if(!dfs(0, i)) {
            vi res;
            res.push_back(path.back());
            path.pop_back();
            while(res.front() != path.back()) {
                res.push_back(path.back());
                path.pop_back();
            }
            res.push_back(res.front());
            cout << res.size() << '\n';
            for(int x : res) cout << x << " "; cout << "\n";
            return;
        }
    }
    cout << "IMPOSSIBLE\n";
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