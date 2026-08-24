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

int inv_for_nCr(int a, int m) { // m = MOD
    return a <= 1 ? a : m - (long long)(m/a) * inv_for_nCr(m % a, m) % m;
}

vector<int> factorial;
vector<int> inverse_factorial;

void precompute_for_nCr(int x) // call this to get precompute
{
    factorial.resize(x+1);
    inverse_factorial.resize(x+1);

    factorial[0] = 1;
    inverse_factorial[0] = inv_for_nCr(1, MOD);
    for(int i = 1 ; i<=x ; i++)
    {
        factorial[i] = (factorial[i-1]*i) % MOD;
        inverse_factorial[i] = (inverse_factorial[i-1]*inv_for_nCr(i, MOD)) % MOD;
    }
}

int nCr(int n, int r)
{
    if(n <= 0 || r<=0) return 1;
    return (factorial[n] * ((inverse_factorial[r]*inverse_factorial[n-r]) % MOD)) % MOD;
}

inline void preprocessing() {

    precompute_for_nCr(1'000'500);

}

void solve(int tc_no) {
    
    // cout << "Case #" << tc_no << ": ";
    int n;
    cin >> n;
    string s;
    cin >> s;

    int cnt[2] = {0, 0};

    for(int i = 1 ; i<n ; i++) {
        if(s[i] == s[i-1]) cnt[s[i]-'0']++;
    }

    int freq[2] = {0,0};
    freq[s[0]-'0'] = 1;
    for(int i = 1 ; i<n ; i++) {
        if(s[i] != s[i-1]) freq[s[i]-'0']++;
    }

    cout << (nCr(cnt[0] + freq[0] - 1, cnt[0]) * nCr(cnt[1] + freq[1] - 1, cnt[1])) % MOD << "\n";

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