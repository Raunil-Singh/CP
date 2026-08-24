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
    tree<T, null_type, less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>;
// order_of_key (k) : Number of items strictly smaller than k .
// find_by_order(k) : K-th element in a set (counting from zero).
// use less_equal for multiple entries

template<typename T>
void read(T& x) {
    cin >> x;
}
template<typename T1, typename T2>
void read(pair<T1, T2>& p) {
    read(p.first);
    read(p.second);
}
template<typename T>
void read(vector<T>& v) {
    for (auto& x : v)
        read(x);
}
template<typename T, size_t N>
void read(array<T, N>& a) {
    for (auto& x : a)
        read(x);
}

#define inp(x) read(x)
#define int int64_t // upto 9.2 * (10^18)
#define uint uint64_t // upto 1.8 * (10^19)
#define all(x) x.begin(), x.end()
#define mpr(x, y) make_pair(x, y)

mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

const long double eps = 1e-12;
constexpr int MOD = 998244353;

inline void preprocessing() {

    // Code here

}

void solve(int tc_no) {
    
    // cout << "Case #" << tc_no << ": ";
    int n, q;
    cin >> n >> q;
    vector<int32_t> v(n); inp(v);

    while(__builtin_popcount(v.size()) != 1) v.push_back(INT_MAX);

    int N = v.size();

    int sze = 21;

    vector<vector<int32_t>> grid_max(sze, vector<int32_t>(N));
    vector<vector<int32_t>> grid_min(sze, vector<int32_t>(N));

    vector<int> state(30);

    grid_max[0] = v;
    grid_min[0] = v;

    for(int i = 1 ; i<sze ; i++) {
        int chunk_size = 1<<i;
        int part = 1<<(i-1);
        for(int p = part ; p<N ; p += chunk_size) {
            if(grid_max[i-1][p-part] > grid_min[i-1][p]) state[i-1]++;
            grid_max[i][p-part] = max(grid_max[i-1][p-part], grid_max[i-1][p]);
            grid_min[i][p-part] = min(grid_min[i-1][p-part], grid_min[i-1][p]);
        }
    }

    int ans = 0;
    for(int i = 0 ; i<30 ; i++) {
        if(state[i]) ans = 1<<i;
    }

    cout << ans << "\n";

    while(q--) {
        int i, x; cin >> i >> x;
        
        v[i] = x;
        int prev_min = grid_min[0][i], prev_max = grid_max[0][i];

        grid_max[0][i] = x;
        grid_min[0][i] = x;
        
        int mask = i;
        for(int ind = 1 ; ind<sze ; ind++) {
            // int chunk_size = 1<<ind;
            int part = 1<<(ind-1);
        
            if(mask & part) { // odd pos
                if(grid_max[ind-1][mask - part] > grid_min[ind-1][mask]) state[ind-1]++;
                if(grid_max[ind-1][mask - part] > prev_min) state[ind-1]--;
                prev_min = grid_min[ind][mask-part];
                prev_max = grid_max[ind][mask-part];
                grid_max[ind][mask-part] = max(grid_max[ind-1][mask-part], grid_max[ind-1][mask]);
                grid_min[ind][mask-part] = min(grid_min[ind-1][mask-part], grid_min[ind-1][mask]);
                mask -= part;
            } else { // even pos
                if(mask + part >= N) continue;
                if(grid_max[ind-1][mask] > grid_min[ind-1][mask+part]) state[ind-1]++;
                if(prev_max > grid_min[ind-1][mask+part]) state[ind-1]--;
                prev_min = grid_min[ind][mask];
                prev_max = grid_max[ind][mask];
                grid_max[ind][mask] = max(grid_max[ind-1][mask+part], grid_max[ind-1][mask]);
                grid_min[ind][mask] = min(grid_min[ind-1][mask+part], grid_min[ind-1][mask]);
            }
        }
        ans = 0;
        for(int i = 0 ; i<30 ; i++) {
            if(state[i]) ans = 1<<i;
        }

        cout << ans << "\n";
    }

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