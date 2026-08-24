#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <string>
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

int digit_count(int x) {
    int cnt = 0;
    while(x) {
        cnt++;
        x/=10;
    }
    return cnt;
}

void solve(int tc_no) {
    
    // cout << "Case #" << tc_no << ": ";
    int a, n;
    cin >> a >> n;
    vector<int> d(n); inp(d);

    set<int> digits(all(d));

    string s = to_string(a);

    reverse(all(s));

    // cout << s << "@@\n";
    int init = s.length();
    int last = 0;
    while(s.size() > 0 && digits.find(s.back()-'0') != digits.end()) { last = s.back() - '0'; s.pop_back(); }

    // cout << s.length() << "**\n";
    if(s.size() == 0) {
        cout << "0\n";
        return;
    }

    reverse(all(s));

    a = stoll(s);

    int ans = LLONG_MAX;
    if(init == s.length() && s.length() > 1) {
        int num = 0;
        for(int i = 1 ; i<s.length() ; i++) {
            num = num*10 + d.back();
        }
        ans = min(ans, abs(a - num));
        // cout << "Num1:" << num << "\n";
    }

    int num = -1;
    for(int i = d.size()-1 ; i>=0 ; i--) if(d[i] > last) num = d[i];

    if(num != -1) {
        int new_a = last;
        for(int i = 0 ; i<s.length() ; i++) {
            new_a *= 10;
            num = num*10 + d[0];
        }
        ans = min(ans, abs(num - (new_a + a)));
        // cout << "Num2:" << num << "\n";
    }

    num = -1;
    for(int i = d.size()-1 ; i>=0 ; i--) if(d[i] > (s.front()-'0')) num = d[i];

    if(num != -1) {
        for(int i = 1 ; i<s.length() ; i++) num = num*10 + d[0];
        ans = min(ans, abs(num - a));
        // cout << "Num3:" << num << "\n";
    }

    num = -1;
    for(int i = 0 ; i<d.size() ; i++) if(d[i] <= (s.front()-'0')) num = d[i];

    if(num != -1) {
        for(int i = 1 ; i<s.length() ; i++) num = num*10 + d.back();
        ans = min(ans, abs(a - num));
        // cout << "Num4:" << num << "\n";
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