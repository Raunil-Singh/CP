#include <algorithm>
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


vector<pair<int, int>> vp1(2000100), vp(2000100);
vector<int> all_x(2000100);
vector<int> m(2000100), M(2000100);

void solve(int tc_no) {
    
    // cout << "Case #" << tc_no << ": ";
    int n;
    cin >> n;
    for(int i = 0 ; i<n ; i++) {
        int x, y; cin >> x >> y;
        vp[i] = {y, x};
        vp1[i] = {x, y};
    }

    sort(vp1.begin(), vp1.begin()+n);

    all_x.clear();
    for(int i = 0 ; i<n ; i++) {
        if(all_x.size() == 0 || vp1[i].first != all_x.back()) all_x.push_back(vp1[i].first);
    }

    sort(vp.begin(), vp.begin()+n);

    m[n-1] = vp[n-1].second;
    for(int i = n-2 ; i>=0 ; i--) m[i] = min(m[i+1], vp[i].second);

    M[n-1] = vp[n-1].second;
    for(int i = n-2 ; i>=0 ; i--) M[i] = max(M[i+1], vp[i].second);

    int prev = INT_MIN;

    vp.emplace_back(INT_MAX, INT_MAX);

    int lower_min = INT_MAX, lower_max = INT_MIN;
    int ans = 0;
    for(int i = 0 ; i<n ; i++) {

        int x = vp[i].second, y = vp[i].first;

        int left = 0, right = 0;
        
        if(y == prev)  goto UPDATE;
        else prev = y;

        // cout << "New level\n";
 
        left = max(m[i], lower_min);
        right = min(M[i], lower_max);

        if(left >= right) goto UPDATE;

        ans += lower_bound(all(all_x), right) - lower_bound(all(all_x), left);

        // cout << left << " " << right << " " << ans << "\n";

        UPDATE:
        lower_max = max(lower_max, x);
        lower_min = min(lower_min, x);
    }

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