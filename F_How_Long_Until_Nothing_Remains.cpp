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

int count_inner_unset_bits(int x) {
    int cnt = 0;
    for(int i = 1 ; i<=x ; i<<=1) cnt += ((x&i) > 0);
    return cnt;
}


void solve(int tc_no) {
    
    // cout << "Case #" << tc_no << ": ";
    int n;
    cin >> n;

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> odd;
    vector<int> even;

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> todd;
    vector<int> teven;

    for(int i = 0 ; i<n ; i++) {
        int x; cin >> x;
        if(x&1) odd.push({count_inner_unset_bits(x), x});
        else even.push_back(x);
    }

    int ans = 0;
    while(odd.size() + even.size()) {
        
        while(!todd.empty()) todd.pop();
        teven.clear();

        if(odd.size() > 0) {
            auto [x, top] = odd.top(); odd.pop();
            top>>=1;
            if(top&1) {
                todd.push({count_inner_unset_bits(top), top});
            } else if(top != 0) {
                teven.push_back(top);
            }
            while(!odd.empty()) {
                auto [a, num] = odd.top(); odd.pop();
                if(((num+1)/2)&1) todd.push({count_inner_unset_bits((num+1)/2), (num+1)/2});
                else teven.push_back((num+1)/2);
            }
            for(auto x : even) {
                if(((x+1)/2) % 2 == 0) teven.push_back((x+1)/2);
                else todd.push({count_inner_unset_bits((x+1)/2), (x+1)/2}); 
            
            }
        } else {
            while(!odd.empty()) {
                auto [a, num] = odd.top(); odd.pop();
                if(((num+1)/2)&1) todd.push({count_inner_unset_bits((num+1)/2), (num+1)/2});
                else teven.push_back((num+1)/2);
            }
            for(auto x : even) {
                if(((x+1)/2) % 2 == 0) teven.push_back((x+1)/2);
                else todd.push({count_inner_unset_bits((x+1)/2), (x+1)/2}); 
            
            }
        }
        ans++;

        swap(odd, todd);
        swap(even, teven);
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