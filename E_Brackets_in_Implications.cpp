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
    int n;
    cin >> n;
    vector<int> v(n); inp(v);

    if(v.back()) {
        cout << "NO\n";
        return;
    }

    function<string(int, int)> group = [&](int l, int r) -> string {
        if(l==r) return "(" + to_string(v[l]) + ")";
        if(l>r) return "";
        return "(" + group(l, l) + "->" + group(l+1, r) + ")";
        return "";
    };

    if((accumulate(all(v), (int)0) < n-1)) {
        for(int i = 0 ; i<n-2 ; i++) {
            if(v[i] == 0) goto OUT;
        }
        cout << "NO\n";
        return;
    }
    OUT:;

    int pos = 0;
    for(int i = 0 ; i<n-1 ; i++) {
        if(v[i] == 0) {
            pos = i;
            break;
        }
    }

    cout << "YES\n";

    string l = group(0, pos-1);
    string m = group(pos, n-2);
    string r = group(n-1, n-1);

    if(l.size() > 0 && m.size() > 0) l = "(" + l + "->" + m + ")";
    else if(l.size() == 0) l = m;

    if(l.size() > 0 && r.size() > 0) l = "(" + l + "->" + r + ")";
    else if(l.size() == 0) l = r;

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
    // cin >> t; // Update me!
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