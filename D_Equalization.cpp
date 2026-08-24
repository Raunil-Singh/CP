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

constexpr int bit_count = 60;
constexpr int inf = (1LL<<62);

int dp_cost[bit_count+1][bit_count+1]; // stores the cost

int dp_over_del[bit_count+1][bit_count+1];

inline void preprocessing() {

    for(int i = 0 ; i<=bit_count ; i++) {
        for(int j = 0 ; j<=bit_count ; j++) {
            dp_cost[i][j] = inf;

            if(i == 0 && j == 0) { dp_cost[0][0] = 0; }

            for(int k = 0 ; k<=bit_count && k<=max(i, j) ; k++) {
                int mask = (1LL<<k);
                if(i>=k && dp_cost[i-k][j] < inf && (dp_cost[i-k][j]&mask) == 0) {
                    if(dp_cost[i][j] > dp_cost[i-k][j] + mask) {
                        dp_cost[i][j] = dp_cost[i-k][j] + mask;
                    }
                }
                if(j>=k && dp_cost[i][j-k] < inf && (dp_cost[i][j-k]&mask) == 0) {
                    if(dp_cost[i][j] > dp_cost[i][j-k] + mask) {
                        dp_cost[i][j] = dp_cost[i][j-k] + mask;
                    }
                }
            }
        }
    }

    for(int i = 0 ; i<=bit_count ; i++) {
        for(int j = 0 ; j<=bit_count ; j++) {
            dp_over_del[i][j] = dp_cost[i][j];
        }
    }

    for(int i = bit_count ; i>=0 ; i--) {
        for(int j = bit_count ; j>=0 ; j--) {
            if(i<bit_count) dp_over_del[i][j] = min(dp_over_del[i][j], dp_over_del[i+1][j]);
            if(j<bit_count) dp_over_del[i][j] = min(dp_over_del[i][j], dp_over_del[i][j+1]);
        }
    }
    
}

void solve(int tc_no) {
    
    // cout << "Case #" << tc_no << ": ";
    int x, y;
    cin >> x >> y;
    vector<int> a;
    vector<int> b;

    while(x) {
        a.push_back(x&1);
        x>>=1;
    }
    while(y) {
        b.push_back(y&1);
        y>>=1;
    }

    a.push_back(0);
    b.push_back(0);

    reverse(all(a));
    reverse(all(b));

    int t = 0;
    while(t<a.size() && t<b.size() && a[t] == b[t]) t++;

    int del_x = a.size() - t;
    int del_y = b.size() - t;

    int ans = dp_over_del[a.size()-1][b.size()-1];
    for(int i = 0 ; i<=t ; i++) ans = min(ans, dp_cost[del_x+i][del_y+i]);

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