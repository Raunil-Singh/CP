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
    int n, k1, k2;
    cin >> n >> k1 >> k2;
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
        if(d > k2) return;
        dist.push_back(d);
        for(int next : adj[curr]) {
            if(next == prev || marked[next]) continue;
            self(self, curr, next, d+1, dist);
        }
    };

    vi all_dists, dists;
    vi all_vals, vals;

    auto process_centroid = [&](int centroid) -> int {
        all_dists.push_back(1);

        int ans = 0;
        for(int next : adj[centroid]) {
            if(marked[next]) continue;
            
            dists.push_back(0);
            
            get_distances(get_distances, -1, next, 1, vals);
            
            for(int d : vals) {
                if(dists.size() <= d) dists.push_back(0);
                dists[d]++;
                all_vals.push_back(d);
            }
            for(int p = ((int)dists.size())-2 ; p>=0 ; p--) dists[p] += dists[p+1];
            int last = dists.size() - 1;
            for(int d : vals) {
                int a = 0; // cnt >= k1 - d
                int b = 0; // cnt >= k2 - d + 1
                if(k1 - d <= last) a = dists[max(0LL, k1-d)];
                if(k2 - d + 1 <= last) b = dists[max(0LL, k2-d + 1)];
                
                ans -= a - b;
            }

            vals.clear();
            dists.clear();
        }

        int direct_paths = 0;

        for(int d : all_vals) {
            if(all_dists.size() <= d) all_dists.push_back(0);
            all_dists[d]++;
            if(k1 <= d && d <= k2) direct_paths++;
        }

        for(int p = ((int)all_dists.size())-2 ; p>=0 ; p--) all_dists[p] += all_dists[p+1];
        int last = all_dists.size() - 1;
        for(int d : all_vals) {
            int a = 0; // cnt >= k1 - d
            int b = 0; // cnt >= k2 - d + 1
            if(k1 - d <= last) a = all_dists[max(0LL, k1-d)];
            if(k2 - d + 1 <= last) b = all_dists[max(0LL, k2-d + 1)];
            
            ans += a - b;
        }

        all_vals.clear();
        all_dists.clear();
        
        return (ans + direct_paths)/2;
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