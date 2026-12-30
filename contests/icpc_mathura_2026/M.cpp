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
    vector<set<int>> adj(n+1);
    for(int i = 0 ; i<m ; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].insert(b);
        adj[b].insert(a);
    }

    int cnt = 0;
    int mx = 0;
    set<int> s;
    for(int i = 1 ; i<=n ; i++) {
        if(adj[i].size() > 1) s.insert(i);
        if(adj[i].size() > 2) cnt++;
        if(adj[mx].size() < adj[i].size()) mx = i;
    }

    if(cnt > 1) {
        cout << "Bob\n";
        return;
    }

    if(cnt == 0 && s.size() < 10) for(int i = 1 ; i<=n ; i++) {
        bool flag = true;
        for(int node : s) {
            if(i == node || adj[i].find(node) != adj[i].end()) continue;
            else flag = false;
        }
        if(flag) {
            cout << "Alice\n";
            return;
        }
    } else {
        bool flag = true;
        for(int node : s) {
            if(mx == node || adj[mx].find(node) != adj[mx].end()) continue;
            else flag = false;
        }
        if(flag) {
            cout << "Alice\n";
            return;
        }
    }

    // all max deg 2

    cout << "Bob\n";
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
    cin >> t; // Update me!
    for(int i{1} ; i<=t ; i++)
        solve(i);

    return 0;
}