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
    vector<int> h(n); inp(h);

    vector<int> ansr(n);

    int maxh_pos = max_element(all(h)) - h.begin();

    stack<int> st; // pos
    st.push(maxh_pos);
    for(int i = maxh_pos - 1 ; (i + 2*n) % n != maxh_pos ; i--) {
        while(!st.empty() && h[st.top()] < h[(i + 2*n) % n]) st.pop();
        ansr[(i + 2*n) % n] = ansr[st.top()] + h[(i + 2*n) % n] * ((st.top() - i + 4*n) % n);
        st.push((i+10*n) % n);
    }

    vector<int> ansl(n);

    st.push(maxh_pos);
    for(int i = maxh_pos + 2 ; i%n != (maxh_pos+1)%n ; i++) {
        while(!st.empty() && h[st.top()] < h[(i - 1 + 2*n) % n]) st.pop();
        ansl[i%n] = ansl[(st.top()+1) % n] + h[(i - 1 + 2*n) % n] * ((i-1+n-st.top()) % n);
        st.push((i+10*n - 1) % n);
    }

    for(int i = 0 ; i<n ; i++) cout << ansl[i] + ansr[i] << " ";
    cout << "\n";

}
// Note: Ensure all template parameters are updated!

/****              Algorithm keypoints:
    here:
    
    make the cyclic array linear
    next greater for the right and prev greater for the left
    pre-compute the amount of water trapped
    
    use the mapping built in step1 to find out how much water when ith is zero (simply left trapped + right trapped)
    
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