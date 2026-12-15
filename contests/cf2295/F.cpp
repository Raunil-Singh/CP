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
constexpr int inf = (1LL<<60);

void preprocessing() {
}

void solve(int tc_no) {
    int n, m, S;
    cin >> n >> m >> S;
    vector<set<int>> adj(n+1);
    vi h(n+1);
    for(int i = 1 ; i<=n ; i++) cin >> h[i];
    vi dist(n+1, inf);
    for(int i = 0 ; i<m ; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].insert(b);
        adj[b].insert(a);
    }
    queue<int> q;
    priority_queue<int> pot;
    q.push(S);
    vi spring(n+1, 0);
    for(int lvl = 0 ; !q.empty() ; lvl++) {
        int x = q.size();
        while(x--) {
            int curr = q.front(); q.pop();
            dist[curr] = lvl;
            set<int> temp = adj[curr];
            for(int next : temp) {
                if(h[next] > h[curr]) continue;
                if(dist[next] > lvl + 1) {
                    dist[next] = lvl + 1;
                    adj[curr].erase(next);
                    q.push(next);
                }
                if(spring[next] < 2*h[curr] - h[next]) {
                    spring[next] = 2*h[curr] - h[next];
                    pot.push(next);
                }
            }
        }
        int p = -1;
        while(!pot.empty()) {
            int curr = pot.top(); pot.pop();
            if(curr == p) continue;
            p = curr;
            vector<pair<int, int>> temp;
            for(int next : adj[curr]) {
                temp.push_back({h[next], next});
            }
            sort(all(temp));
            for(auto [hnext, next] : temp) {
                if(hnext > spring[curr]) break;
                if(dist[next] > lvl + 1) {
                    dist[next] = lvl + 1;
                    if(h[curr] < h[next]) adj[curr].erase(next);
                    q.push(next);
                }
            }
        }
    }

    for(int i = 1 ; i<=n ; i++) cout << (dist[i] == inf ? -1 : dist[i]) << " "; cout << "\n";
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