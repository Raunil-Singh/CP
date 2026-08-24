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

struct LazySegTree {
    int n;
    vector<int> seg, lazy;
    vector<bool> marked;

    LazySegTree(int sz) {
        n = sz;
        seg.assign(4 * n, 0);
        lazy.assign(4 * n, 0);
        marked.assign(4 * n, false);
    }

    void build(int idx, int l, int r, const vector<int>& a) {
        if (l == r) {
            seg[idx] = a[l];
            return;
        }

        int mid = (l + r) >> 1;
        build(idx * 2, l, mid, a);
        build(idx * 2 + 1, mid + 1, r, a);

        seg[idx] = seg[idx * 2] + seg[idx * 2 + 1];
    }

    void apply(int idx, int l, int r, int val) {
        seg[idx] = (r - l + 1) * val;
        lazy[idx] = val;
        marked[idx] = true;
    }

    void push(int idx, int l, int r) {
        if (!marked[idx] || l == r) return;

        int mid = (l + r) >> 1;

        apply(idx * 2, l, mid, lazy[idx]);
        apply(idx * 2 + 1, mid + 1, r, lazy[idx]);

        marked[idx] = false;
    }

    void update(int idx, int l, int r,
                int ql, int qr, int val) {
        if (qr < l || r < ql) return;

        if (ql <= l && r <= qr) {
            apply(idx, l, r, val);
            return;
        }

        push(idx, l, r);

        int mid = (l + r) >> 1;

        update(idx * 2, l, mid, ql, qr, val);
        update(idx * 2 + 1, mid + 1, r, ql, qr, val);

        seg[idx] = seg[idx * 2] + seg[idx * 2 + 1];
    }

    int query(int idx, int l, int r,
                    int ql, int qr) {
        if (qr < l || r < ql) return 0;

        if (ql <= l && r <= qr)
            return seg[idx];

        push(idx, l, r);

        int mid = (l + r) >> 1;

        return query(idx * 2, l, mid, ql, qr)
             + query(idx * 2 + 1, mid + 1, r, ql, qr);
    }

    int walk(int idx, int l, int r) {        
        if(l == r) return l;

        push(idx, l, r);

        int mid = (l + r) >> 1;

        int right = query(mid + 1, r);
        if(right >= r - mid) return walk(idx * 2, l, mid);
        else return walk(idx * 2 + 1, mid+1, r);
    }

    // wrappers
    void build(const vector<int>& a) {
        build(1, 0, n - 1, a);
    }

    void update(int l, int r, int val) {
        update(1, 0, n - 1, l, r, val);
    }

    int query(int l, int r) {
        return query(1, 0, n - 1, l, r);
    }

    int walk() {
        return walk(1, 0, n - 1);
    }

};

void solve(int tc_no) {
    
    int n, q;
    cin >> n >> q;

    LazySegTree seg(n);
    seg.build(vector<int>(n));

    while(q--) {
        int x;
        cin >> x;
        if(x == 2) {
            int sum = seg.query(0, n-1);
            seg.update(0, n-1, 0);
            if(sum) seg.update(n-sum, n-1, 1);
        } else if(x == 1) {
            int l, r; cin >> l >> r; l--; r--;
            seg.update(l, r, 1);
        } else {
            int l, r; cin >> l >> r; l--; r--;
            seg.update(l, r, 0);
        }
        if(seg.query(0, n-1) == n) { cout << "1\n"; continue; }
        int pos = seg.walk();
        int ops = seg.query(0, pos);
        cout << ops + 1 << "\n";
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