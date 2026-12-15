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
    vvi edges(m, vi(3));
    for(auto &x : edges) inp(x);

    vi dist(n+1);
    vi par(n+1);
    bool flag = true;
    int node = 0;
    for(int i = 1 ; i<=n && flag ; i++) {
        flag = false;
        
        for(auto &edge : edges) {
            int a = edge[0], b = edge[1], w = edge[2];
            if(dist[a] + w < dist[b]) {
                flag = true;
                dist[b] = dist[a]+w;
                par[b] = a;
                node = b;
                // cout << i << " => " << node << "\n";
            }
        }

        if(i == n && flag) {
            int steps = n;
            while(steps--) node = par[node];
            cout << "YES\n";
            int tar = node;
            node = par[node];
            stack<int> s;
            s.push(tar);
            while(node != tar) {
                s.push(node);
                node = par[node];
            }
            s.push(node);
            while(!s.empty()) {
                cout << s.top() << " "; s.pop();
            }
            cout << "\n";
            return;
        }
    }

    cout << "NO\n";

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