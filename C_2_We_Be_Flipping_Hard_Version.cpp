#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <numeric>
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
    vector<int> v(n); inp(v);

    vector<int> suff(n+1);
    suff[n] = 0;
    for(int i = n-1 ; i>=0 ; i--) suff[i] += suff[i+1] + v[i];

    int max_sum = accumulate(all(v), (int)0);
    int ind = -1;
    int sum = 0;
    for(int i = 0 ; i<n ; i++) {
        sum += abs(v[i]);
        if(v[i] < 0) continue;
        if(sum - 2*v[i] + suff[i+1] > max_sum) {
            max_sum = sum - 2*v[i] + suff[i+1];
            ind = i;
        }
    }

    // cout << ind << " ** \n";

    vector<int> ans;
    int ind_neg = -1;
    int ind_pos = -1;
    if(ind >= 0) v[ind] *= -1;
    for(int i = 0 ; i<=ind ; i++) {
        if(v[i] > 0) {
            ind_pos = i;
        } else {
            while(ind_pos != -1) {
                ans.push_back(ind_pos);
                ind_pos = ind_neg;
                ind_neg = -1;
            }
            ind_neg = i;
        }
    }
    if(ind >= 0) ans.push_back(ind);

    cout << ans.size() << "\n";
    for(int x : ans) cout << x+1 << " ";
    cout << "\n";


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