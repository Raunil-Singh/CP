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
    queue<int> q;
    q.push(1);
    vi prev(n+1);
    prev[1] = -1;
    while(!q.empty()) {
        int curr = q.front(); q.pop();
        for(int next : adj[curr]) {
            if(prev[curr] == next || prev[next] != 0) continue;
            prev[next] = curr;
            q.push(next);
        }
    }

    // for(int x : prev) cout << x << " "; cout << "\n";

    if(prev[n] == 0) {
        cout << "IMPOSSIBLE\n";
        return;
    }

    vi path;
    int curr = n;
    while(curr != -1) {
        path.push_back(curr);
        curr = prev[curr];
    }
    reverse(all(path));
    cout << path.size() << "\n";
    for(auto x : path) cout << x << " "; cout << "\n";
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