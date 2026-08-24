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

bool check(vector<int> &v, int a, int b) {
    if(a < 0 || b < 0 || a >= v.size() || b >= v.size()) return false;
    bool flag = true;
    swap(v[a], v[b]);
    set<int> seen;
    int prev = -1;
    for(int i = 0 ; i<v.size() ; i++) {
        if(v[i] != prev) {
            if(seen.find(v[i]) != seen.end()) flag = false;
            seen.insert(v[i]);
            prev = v[i];
        }
    }
    swap(v[a], v[b]);
    return flag;
};

void solve(int tc_no) {
    
    // cout << "Case #" << tc_no << ": ";
    int n;
    cin >> n;
    vector<int> v(n); inp(v);

    if(check(v, 0, 0)) {
        cout << "YES\n";
        return;
    }

    int strikes = 0;
    int prev = -1;
    map<int, vector<int>> pos1;
    int reject = -1;
    for(int i = 0 ; i<n ; i++) {
        if(v[i] != prev) {
            if(v[i] != reject && pos1.find(v[i]) != pos1.end()) {
                if(check(v, i, pos1[v[i]].front()-1) || check(v, i, pos1[v[i]].back()+1)) {
                    cout << "YES\n";
                    return;
                } else { reject = v[i]; break; }
            }
            pos1[v[i]].push_back(i);
            prev = v[i];
        }
        pos1[v[i]].push_back(i);
    }

    pos1.clear();
    prev = -1;

    for(int i = 0 ; i<n ; i++) {
        if(v[i] != prev) {
            if(v[i] != reject && pos1.find(v[i]) != pos1.end()) {
                if(check(v, i, pos1[v[i]].front()-1) || check(v, i, pos1[v[i]].back()+1)) {
                    cout << "YES\n";
                    return;
                } else { reject = v[i]; break; }
            }
            pos1[v[i]].push_back(i);
            prev = v[i];
        }
        pos1[v[i]].push_back(i);
    }

    prev = -1;
    pos1.clear();
    reject = -1;
    for(int i = n-1 ; i>=0 ; i--) {
        if(v[i] != prev) {
            if(v[i] != reject && pos1.find(v[i]) != pos1.end()) {
                if(check(v, i, pos1[v[i]].front()-1) || check(v, i, pos1[v[i]].back()+1)) {
                    cout << "YES\n";
                    return;
                } else { reject = v[i]; break; }
            }
            pos1[v[i]].push_back(i);
            prev = v[i];
        }
        pos1[v[i]].push_back(i);
    }

    pos1.clear();
    prev = -1;

    for(int i = n-1 ; i>=0 ; i--) {
        if(v[i] != prev) {
            if(v[i] != reject && pos1.find(v[i]) != pos1.end()) {
                if(check(v, i, pos1[v[i]].front()-1) || check(v, i, pos1[v[i]].back()+1)) {
                    cout << "YES\n";
                    return;
                } else { reject = v[i]; break; }
            }
            pos1[v[i]].push_back(i);
            prev = v[i];
        }
        pos1[v[i]].push_back(i);
    }

    pos1.clear();
    for(int i = 0 ; i<n ; i++) {
        pos1[v[i]].push_back(i);
    }

    reject = -1;
    for(int i = 1 ; i<n+1 ; i++) {
        if(v[i-1] != v[i] && v[i-1] == v[i+1] && v[i] != reject) {
            if(check(v, i, pos1[v[i-1]].front()) || check(v, i, pos1[v[i-1]].back())) {
                cout << "YES\n";
                return;
            } else {
                reject = v[i-1];
            }
        }
    }
    for(int i = 1 ; i<n+1 ; i++) {
        if(v[i-1] != v[i] && v[i-1] == v[i+1] && v[i] != reject) {
            if(check(v, i, pos1[v[i-1]].front()) || check(v, i, pos1[v[i-1]].back())) {
                cout << "YES\n";
                return;
            } else {
                reject = v[i-1];
            }
        }
    }

    reject = -1;
    for(int i = n-2 ; i>0 ; i--) {
        if(v[i-1] != v[i] && v[i-1] == v[i+1] && v[i] != reject) {
            if(check(v, i, pos1[v[i-1]].front()) || check(v, i, pos1[v[i-1]].back())) {
                cout << "YES\n";
                return;
            } else {
                reject = v[i-1];
            }
        }
    }
    for(int i = n-2 ; i>0 ; i--) {
        if(v[i-1] != v[i] && v[i-1] == v[i+1] && v[i] != reject) {
            if(check(v, i, pos1[v[i-1]].front()) || check(v, i, pos1[v[i-1]].back())) {
                cout << "YES\n";
                return;
            } else {
                reject = v[i-1];
            }
        }
    }

    cout << "NO\n";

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