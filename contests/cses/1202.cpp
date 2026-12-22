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
constexpr int MOD = 1'000'000'007;
constexpr int inf = 1LL<<60;

void preprocessing() {
}

void solve(int tc_no) {
    int n, m;
    cin >> n >> m;
    vvpii gadj(n+1);
    for(int i = 0 ; i<m ; i++) {
        int a, b, w;
        cin >> a >> b >> w;
        gadj[a].push_back({b, w});
    }
    
    vi dist(n+1, inf);
    vi ways(n+1, 0);
    ways[1] = 1; dist[1] = 0;
    priority_queue<pii, vpii, greater<>> pq;

    pq.push({0, 1});

    vvi prev_edge(n+1);
    
    while(!pq.empty()) {
        auto [d, curr] = pq.top(); pq.pop();
        if(d > dist[curr]) continue;
        for(auto [next, w] : gadj[curr]) {
            if(dist[next] < d + w) continue;
            if(dist[next] == d + w) {
                (ways[next] += ways[curr]) %= MOD;
                prev_edge[next].push_back(curr);
            } else {
                dist[next] = d + w;
                ways[next] = ways[curr];
                pq.push({d+w, next});
                prev_edge[next] = {curr};
            }
        }
    }

    // for(int x : dist) cout << x << " "; cout << "\n";
    // for(int x : ways) cout << x << " "; cout << "\n";

    vi dep(n+1);
    vvi adj(n+1);
    for(int next = 1 ; next<=n ; next++) {
        dep[next] = prev_edge[next].size();
        for(int curr : prev_edge[next]) adj[curr].push_back(next);
    }

    queue<int> q;
    q.push(1);

    vi shortest(n+1, inf);
    vi longest(n+1);

    shortest[1] = 0;

    while(!q.empty()) {
        int curr = q.front(); q.pop();
        for(int next : adj[curr]) {
            dep[next]--;
            shortest[next] = min(shortest[next], shortest[curr] + 1);
            longest[next] = max(longest[next], longest[curr] + 1);
            if(dep[next] == 0) q.push(next);
        }
    }

    cout << dist[n] << " " << ways[n] << " " << shortest[n] << " " << longest[n] << "\n";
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