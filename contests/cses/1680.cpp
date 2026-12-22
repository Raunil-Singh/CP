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
    vvi gadj(n+1);
    for(int i = 0 ; i<m ; i++) {
        int a, b;
        cin >> a >> b;
        gadj[a].push_back(b);
    }

    vvi adj(n+1);
    vi dep(n+1);
    vi seen(n+1);
    function<void(int)> dfs = [&](int curr) {
        seen[curr] = true;
        for(int next : gadj[curr]) {
            dep[next]++;
            adj[curr].push_back(next);
            if(seen[next]) continue;
            dfs(next);
        }
    };
    dfs(1);

    if(!seen[n]) {
        cout << "IMPOSSIBLE\n";
        return;
    }

    vi prev(n+1);

    queue<int> q;
    q.push(1);
    while(!q.empty()) {
        int curr = q.front(); q.pop();
        for(int next : adj[curr]) {
            dep[next]--;
            if(dep[next] == 0) {
                prev[next] = curr;
                q.push(next);
            }
        }
    }

    stack<int> nodes;
    int node = n;
    while(node != 1) {
        nodes.push(node);
        node = prev[node];
    }
    nodes.push(1);

    cout << nodes.size() << "\n";
    while(!nodes.empty()) {
        cout << nodes.top() << " ";
        nodes.pop();
    }
    cout << "\n";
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