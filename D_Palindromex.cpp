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

void solve(int tc_no) {
    
    // cout << "Case #" << tc_no << ": ";
    int n;
    cin >> n;
    vector<int> v(2*n); inp(v);

    function<bool(int)> check = [&](int mex) -> bool {
        vector<int> temp(mex);
        int left = INT_MAX, right = INT_MIN;
        for(int i = 0 ; i<2*n ; i++) {
            if(v[i] >= mex) continue;
            left = min(left, i);
            right = max(right, i);
        }

        // cout << mex << " " << left << " " << right << "\n";

        bool flag1 = true;
        int a = left, b = right;
        while(a <= b) {
            if(v[a] != v[b]) flag1 = false;
            if(v[a] < mex) temp[v[a]] = 1;
            a++; b--;
             
        }
        int min_ele1 = *min_element(all(temp));

        bool flag2 = true;
        a = left, b = right;
        while(a <= b && v[a]!=v[b]) a++;
        while(a <= b) {
            if(v[a] != v[b]) flag2 = false;
            if(v[a] < mex) temp[v[a]] = 2;
            a++; b--;
        }
        int min_ele2 = *min_element(all(temp));

        bool flag3 = true;
        a = left, b = right;
        while(a <= b && v[a]!=v[b]) b--;
        while(a <= b) {
            if(v[a] != v[b]) flag3 = false;
            if(v[a] < mex) temp[v[a]] = 3;
            a++; b--;
        }
        int min_ele3 = *min_element(all(temp));

        // cout << flag1 << " " << flag2 << " " << flag3 << "\n";

        return (flag1 && min_ele1==1) || (flag2 && min_ele2==2) || (flag3 && min_ele3==3);
    };

    int l = 1, r = n+1;
    while(l+1 < r) {
        int mid = (l+r)/2;
        if(check(mid)) l = mid;
        else r = mid;
        // cout << l << " " << r << "\n";
    }

    cout << l << "\n";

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