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
    vector<int> even, odd;
    ordered_set<int> os_even, os_odd;
    
    for(int i = 0 ; i<n ; i++) {
        int x; cin >> x;
        if(x&1) {
            odd.push_back(x);
            os_odd.insert(x);
        }
        else {
            even.push_back(x);
            os_even.insert(x);
        }
    }

    if(even.size() == 0 || odd.size() == 0) {
        if(even.size() == 0) { even = odd; sort(all(even)); }
        else {odd = even; sort(all(odd)); }
        for(int i = 0 ; i<n ; i++) {
            if(even[i] != odd[i]) {
                cout << "NO\n";
                return;
            }
        }
        cout << "YES\n";
        return;
    }

    bool flag = true;
    int mx = even[0];
    for(int i = 0 ; i<even.size() && flag ; i++) {
        mx = max(mx, even[i]);
        if(mx > even[i]) {
            int cnt = os_odd.order_of_key(even[i]) + (os_odd.size() - os_odd.order_of_key(mx));
            if(cnt <= 0) flag = false;
        }
    }

    mx = odd[0];
    for(int i = 0 ; i<odd.size() && flag ; i++) {
        mx = max(mx, odd[i]);
        if(mx > odd[i]) {
            int cnt = os_even.order_of_key(odd[i]) + (os_even.size() - os_even.order_of_key(mx));
            if(cnt <= 0) flag = false;
        }
    }

    if(flag) cout << "YES\n";
    else cout << "NO\n";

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