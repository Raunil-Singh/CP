#include <algorithm>
#include <bits/stdc++.h>
#include <climits>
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

vector<int> factorize(int x) {
    vector<int> v;
    v.reserve(2*static_cast<int>(sqrt(x)) + 10);
    v.push_back(0);
    for(int i = 1 ; i*i <= x ; i++) {
        int alter = x/i;
        if(alter * i != x) continue;
        v.push_back(i);
        if(alter != i) [[likely]]
        v.push_back(alter); 
    }
    return v;
}

void solve(int tc_no) {
    
    // cout << "Case #" << tc_no << ": ";
    int s, q;
    cin >> s >> q;

    vector<int> factors = factorize(s);

    sort(all(factors));

    map<int, int> level_to_x;
    level_to_x[s+2] = 0;
    level_to_x[0] = LLONG_MAX;
    for(int i = 1 ; i<factors.size() ; i++)
        level_to_x[s/factors[i]] = factors[i];

    vector<int> pref = factors;
    pref[0] = 0;
    for(int i = 1 ; i<factors.size() ; i++) {
        pref[i] = (factors[i] - factors[i-1]) * (s/factors[i]) + pref[i-1];
    }

    factors.push_back(LLONG_MAX);
    pref.push_back(pref.back());

    dbg(level_to_x);
    dbg(factors);
    dbg(pref);

    while(q--) {
        int x, y;
        cin >> x >> y;

        int t = level_to_x.upper_bound(y)->second;

        int ans = 0;
        ans += min(x, t) * y;

        int indt = lower_bound(all(factors), t) - factors.begin();

        int indx = (upper_bound(all(factors), x) - factors.begin()) - 1;

        if(indx >= indt) ans += pref[indx] - pref[indt];
        
        if(t <= x) ans += (s/factors[indx+1]) * (x - factors[indx]);

        dbg(t, indt, indx);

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