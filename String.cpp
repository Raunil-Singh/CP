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

struct Mint
{
    int value;
    static const int MOD_value = MOD;
 
    Mint(long long v = 0)
    {
        value = v % MOD;
        if (value < 0)
            value += MOD;
    }
    Mint(long long a, long long b) : value(0)
    {
        *this += a;
        *this /= b;
    }
 
    Mint &operator+=(Mint const &b)
    {
        value += b.value;
        if (value >= MOD)
            value -= MOD;
        return *this;
    }
    Mint &operator-=(Mint const &b)
    {
        value -= b.value;
        if (value < 0)
            value += MOD;
        return *this;
    }
    Mint &operator*=(Mint const &b)
    {
        value = (long long)value * b.value % MOD;
        return *this;
    }
 
    friend Mint mexp(Mint a, long long e)
    {
        Mint res = 1;
        while (e)
        {
            if (e & 1)
                res *= a;
            a *= a;
            e >>= 1;
        }
        return res;
    }
    friend Mint inverse(Mint a) { return mexp(a, MOD - 2); }
 
    Mint &operator/=(Mint const &b) { return *this *= inverse(b); }
    friend Mint operator+(Mint a, Mint const b) { return a += b; }
    friend Mint operator-(Mint a, Mint const b) { return a -= b; }
    friend Mint operator-(Mint const a) { return 0 - a; }
    friend Mint operator*(Mint a, Mint const b) { return a *= b; }
    friend Mint operator/(Mint a, Mint const b) { return a /= b; }
    friend std::ostream &operator<<(std::ostream &os, Mint const &a) { return os << a.value; }
    friend bool operator==(Mint const &a, Mint const &b) { return a.value == b.value; }
    friend bool operator!=(Mint const &a, Mint const &b) { return a.value != b.value; }
};

void solve(int tc_no) {
    
    // cout << "Case #" << tc_no << ": ";
    int n;
    string a, b, c;
    cin >> n;
    cin >> a >> b >> c;

    int given_x = a.length()-1, given_y = b.length()-1, given_z = c.length()-1;

    while(a.size() <= 11) a.push_back('#');
    while(b.size() <= 11) b.push_back('#');
    while(c.size() <= 11) c.push_back('#');

    vector<vector<vector<Mint>>> prev(11, vector<vector<Mint>>(11, vector<Mint>(11)));
    vector<vector<vector<Mint>>> curr(11, vector<vector<Mint>>(11, vector<Mint>(11)));

    prev[0][0][0] = 1;

    for(int i = 0 ; i<n ; i++) {
        for(char ch = 'a' ; ch <= 'z' ; ch++) {
            for(int x = 0 ; x<11 ; x++) for(int y = 0 ; y<11 ; y++) for(int z = 0 ; z<11 ; z++) {
                int next_a = x, next_b = y, next_c = z; 
                if(a[x] == ch) next_a++;
                if(b[y] == ch) next_b++;
                if(c[z] == ch) next_c++;
                curr[next_a][next_b][next_c] += prev[x][y][z];
            }
        }
        swap(curr, prev);
        for(int x = 0 ; x<11 ; x++) for(int y = 0 ; y<11 ; y++) for(int z = 0 ; z<11 ; z++) curr[x][y][z] = 0;
    }

    Mint ans = 0;
    for(int i = 0 ; i<=given_x ; i++) {
        for(int j = 0 ; j<=given_y ; j++) {
            for(int k = 0 ; k<=given_z ; k++) {
                ans += prev[i][j][k];
            }
        }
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