#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
using namespace std;

template <typename T>
using ordered_set = tree<T, null_type, less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>;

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
    int n, k;
    cin >> n >> k;
    vvi adj(n+1);
    for(int i = 1 ; i<n ; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vi sze(n+1);
    vi marked(n+1);

    auto find_sizes = [&](auto && self, int prev, int curr) -> void {
        sze[curr] = 1;
        for(int next : adj[curr]) {
            if(prev == next || marked[next]) continue;
            self(self, curr, next);
            sze[curr] += sze[next];
        }
    };

    auto get_centroid = [&](int curr, int tree_sze) -> int {
        int prev = -1;
        while(true) {
            int up_next = curr;
            for(int next : adj[curr]) {
                if(prev == next || marked[next]) continue;
                if(sze[next] * 2 > tree_sze) {
                    up_next = next;
                }
            }
            if(up_next == curr) return curr;
            prev = curr;
            curr = up_next;
        }
        return -1;
    };

    auto get_distances = [&](auto && self, int prev, int curr, int d, vi & dist) -> void {
        if(d > k) return;
        dist.push_back(d);
        for(int next : adj[curr]) {
            if(next == prev || marked[next]) continue;
            self(self, curr, next, d+1, dist);
        }
    };

    auto process_centroid = [&](int centroid) -> int {
        vi all_dist;
        all_dist.push_back(1);

        int ans = 0;
        for(int next : adj[centroid]) {
            if(marked[next]) continue;
            
            vi dist;
            get_distances(get_distances, -1, next, 1, dist);
            
            for(int d : dist) {
                if(k >= d + all_dist.size()) continue;
                ans += all_dist[k-d];
            }

            for(int d : dist) {
                if(d >= all_dist.size()) all_dist.push_back(0);
                all_dist[d]++;
            }
        }
        return ans;
    };

    auto decompose = [&](auto && self, int v) -> int {
        find_sizes(find_sizes, -1, v);
        int centroid = get_centroid(v, sze[v]);
    
        marked[centroid] = 1;

        int ans = 0;
        ans = process_centroid(centroid);

        for(int u : adj[centroid]) {
            if(!marked[u]) ans += self(self, u);
        }
        return ans;
    };

    cout << decompose(decompose, 1) << "\n";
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