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

class SegmentTree {
private:
    int n;
    vector<int> tree;

    void build(int node, int start, int end, const vector<int>& arr) {
        if (start == end) {
            tree[node] = arr[start];
            return;
        }

        int mid = (start + end) / 2;

        build(2 * node, start, mid, arr);
        build(2 * node + 1, mid + 1, end, arr);

        tree[node] = max(tree[2 * node], tree[2 * node + 1]);
    }

    void update(int node, int start, int end, int idx, int val) {
        if (start == end) {
            tree[node] = val;
            return;
        }

        int mid = (start + end) / 2;

        if (idx <= mid)
            update(2 * node, start, mid, idx, val);
        else
            update(2 * node + 1, mid + 1, end, idx, val);

        tree[node] = max(tree[2 * node], tree[2 * node + 1]);
    }

    int query(int node, int start, int end, int l, int r) {
        // No overlap
        if (r < start || end < l)
            return INT_MIN;

        // Complete overlap
        if (l <= start && end <= r)
            return tree[node];

        // Partial overlap
        int mid = (start + end) / 2;

        int leftMax = query(2 * node, start, mid, l, r);
        int rightMax = query(2 * node + 1, mid + 1, end, l, r);

        return max(leftMax, rightMax);
    }

public:
    SegmentTree(const vector<int>& arr) {
        n = arr.size();
        tree.resize(4 * n);
        build(1, 0, n - 1, arr);
    }

    void update(int idx, int val) {
        update(1, 0, n - 1, idx, val);
    }

    int query(int l, int r) {
        return query(1, 0, n - 1, l, r);
    }
};

void solve(int tc_no) {
    
    // cout << "Case #" << tc_no << ": ";
    int n, m, q;
    cin >> n >> m >> q;

    SegmentTree cnt(vector<int>(n+2));
    
    vector<pair<int, int>> events(m);
    for(auto &p : events) cin >> p.first >> p.second;

    sort(all(events), [&](const auto &a, const auto &b) {
        return a.second <= b.second;
    });

    map<pair<int, int>, queue<int>> queries_map;
    vector<pair<int, int>> queries(q);
    for(int i = 0 ; i<q ; i++) {
        int a, b; cin >> a >> b;
        queries[i] = {a, b};
        queries_map[queries[i]].push(i);
    }

    sort(all(queries), [&](const auto &a, const auto &b) {
        return (a.second < b.second) || (a.second == b.second && a.first >= b.first);
    });

    vector<int> ans(q);

    int next_to_add = 0;
    for(auto [start, end] : queries) {
        cout << "Query:" << start << ' ' << end << "\n";
        map<int, set<int>> mpp;
        while(next_to_add < m && events[next_to_add].second <= end) {
            cout << "found : " << events[next_to_add].first << " " <<events[next_to_add].second << "\n";
            mpp[events[next_to_add].first].insert(events[next_to_add].second);
            next_to_add++;
        }
        for(auto itr = mpp.rbegin() ; itr != mpp.rend() ; itr++) {
            int eve_st = itr->first;
            int curr = cnt.query(eve_st, n+1);
            for(auto eve_en : itr->second) {
                curr = max(curr, 1 + cnt.query(eve_en+1, n+1));
            }
            cnt.update(eve_st, curr);
            cout << "\tevent start -> " << eve_st << " -- " << curr << "\n";
        }

        int idx = queries_map[{start, end}].front(); queries_map[{start, end}].pop();
        ans[idx] = cnt.query(start, n+1) - cnt.query(end+1, n+1);
    }
    
    for(int x : ans) cout << x << "\n";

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