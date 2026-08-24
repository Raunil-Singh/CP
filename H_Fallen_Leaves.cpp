#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
using namespace std;

#ifdef BG // use flag -DBG when compiling to enable
#include <dbg.h>
#define FAST_IO ;
#else
#define dbg(x, ...) ;
#endif

template <typename T>
using ordered_set =
    tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
// order_of_key (k) : Number of items strictly smaller than k .
// find_by_order(k) : K-th element in a set (counting from zero).
// use less_equal for multiple entries

#define int int64_t // upto 9.2 * (10^18)
#define uint uint64_t // upto 1.8 * (10^19)
#define inp(v) for(auto &temporary_variable : v) cin >> temporary_variable
#define all(x) x.begin(), x.end()
#define mpr(x, y) make_pair(x, y)

mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

const long double eps = 1e-12;
#define MOD ((int64_t) 998244353)

inline void preprocessing() {

    // Code here

}

void solve(int tc_no) {
    
    // cout << "Case #" << tc_no << ": ";
    int n;
    cin >> n;
    
    vector<set<int>> adj(n+1);
    vector<set<int>> adj2(n+1);
    for(int i = 1 ; i<n ; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].insert(b);
        adj[b].insert(a);
        adj2[a].insert(b);
        adj2[b].insert(a);
    }

    queue<int> q;
    for(int i = 1 ; i<=n ; i++) {
        if(adj[i].size() == 1) {
            q.push(i);
        }
    }

    int root = -1;
    while(!q.empty()) {
        int curr = q.front();
        q.pop();

        if(adj[curr].size() == 0) {
            root = curr;
            continue;
        }
        int next = *adj[curr].begin();
    
        adj[next].erase(curr);
        if(adj[next].size() == 1) q.push(next);
    }

    // adj = std::move(adj2);

    cout << "Root = " << root << "\n";

    int ans = 0;
    function<int(int, int)> dfs = [&](int prev, int curr) -> int {
        int cst = 0;
        
        vector<int> vals;
        for(int next : adj2[curr]) {
            if(next == prev) continue;
            vals.push_back(dfs(curr, next));
            cout << curr << " -> " << next << " " << vals.back() << "\n";
        }
        
        if(vals.size() == 0 && adj2[curr].size() == 1) return 1;
        sort(all(vals), greater());
        while(vals.size() > 0 && vals.back() == INT_MIN) vals.pop_back();
        while(vals.size() > 1) {
            ans += vals.back(); vals.pop_back();
            ans += vals.back(); vals.pop_back();
        }
        
        if(vals.size() == 0) return INT_MIN;
        else return vals.back() + 1;
    };

    dfs(-1, root);

    cout << ans << "\n";

}
// Note: Ensure all template parameters are updated!

/****              Algorithm keypoints:
    here:
    
    
    
****/

int32_t main() {
    #ifdef BG
    auto begin = std::chrono::high_resolution_clock::now();
    #else
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    #endif

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    // cout << fixed;
    cout << setprecision(10);

    preprocessing();

    int t{1};
    cin >> t; // Update me!
    for(int i{1} ; i<=t ; i++)
        solve(i);

    #ifdef BG
    auto end = std::chrono::high_resolution_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);
    cerr << "Time measured: " << elapsed.count() * 1e-9 << " seconds.\n"; 
    #endif

    return 0;
}


// ======= CHECKLIST =======
// Notebook  : 
// Using it? : 
// Sol Proof : 
// algo noted: 
// Update the number of testcases: 
// Start coding ;)