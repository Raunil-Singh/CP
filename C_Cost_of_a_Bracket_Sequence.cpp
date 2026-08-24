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
    int n, k;
    cin >> n >> k;
    string s; cin >> s;

    vector<int> state(n);
    stack<int> q;

    for(int i = 0 ; i<n ; i++) {
        if(s[i] == '(') {
            q.push(i);
        } else if(!q.empty()){
            state[q.top()] = 2;
            q.pop();
            state[i] = 2;
        }
    }

    // for(int x : state) cout << x;
    // cout << "\n";

    int pos_open = INT_MAX, pos_close = INT_MIN;
    for(int i = 0 ; i<n ; i++) {
        if(s[i] == '(' && state[i] == 0) {
            if(pos_open == INT_MAX) pos_open = i;
        }
    }
    for(int i = n-1 ; i>=0 ; i--) {
        if(s[i] == ')' && state[i] == 0) {
            if(pos_close == INT_MIN) pos_close = i;
        }
    }

    for(int i = 0 ; i<n ; i++) {
        if(state[i] < 2 || k == 0) continue;
        if(s[i] == '(' && pos_close >= i) { state[i] = 1; k--; }
        else if(s[i] == ')' && pos_open <= i) { state[i] = 1; k--; }
    }

    for(int i = 0 ; i<n ; i++) {
        if(k == 0) continue;
        if(s[i] == '(' && pos_close < i && i < pos_open) {
            state[i] = 1;
            k--;
        }
    }

    // cout << pos_close << " " << pos_open << "\n";

    for(int &x : state) {
        cout << x % 2;
    }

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