#include <iostream>
#include <vector>
#include <algorithm>

constexpr int MOD = 1'000'000'007;

class SegmentTree {
    int n;
    std::vector<long long> tree;

public:
    SegmentTree(const std::vector<long long>& a) {
        n = a.size();
        tree.resize(4 * n);
        build(1, 0, n - 1, a);
    }

    void build(int node, int l, int r, const std::vector<long long>& a) {
        if (l == r) {
            tree[node] = a[l];
            return;
        }

        int mid = (l + r) / 2;
        build(2 * node, l, mid, a);
        build(2 * node + 1, mid + 1, r, a);

        tree[node] = (tree[2 * node] + tree[2 * node + 1]) % MOD;
    }

    void update(int node, int l, int r, int idx, long long val) {
        if (l == r) {
            tree[node] = val;
            return;
        }

        int mid = (l + r) / 2;

        if (idx <= mid)
            update(2 * node, l, mid, idx, val);
        else
            update(2 * node + 1, mid + 1, r, idx, val);

        tree[node] = (tree[2 * node] + tree[2 * node + 1]) % MOD;
    }

    long long query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql)
            return 0;

        if (ql <= l && r <= qr)
            return tree[node];

        int mid = (l + r) / 2;

        return (query(2 * node, l, mid, ql, qr)
             + query(2 * node + 1, mid + 1, r, ql, qr)) % MOD;
    }

    void update(int idx, long long val) {
        update(1, 0, n - 1, idx, val);
    }

    long long query(int l, int r) {
        return query(1, 0, n - 1, l, r);
    }
};

int main() {
    int n;
    std::cin >> n;
    std::vector<int> x(n);
    for(int &t : x) std::cin >> t;

    SegmentTree seg(std::vector<long long>(n, 0));

    std::vector<std::pair<int, int>> vp(n);

    for(int i = 0 ; i<n ; i++) {
        vp[i] = {x[i], i};
    }

    std::sort(vp.begin(), vp.end(), [](const auto& a, const auto& b) -> bool {
        return (a.first < b.first || (a.first == b.first && b.second < a.second));
    });

    for(auto [val, pos] : vp) {
        int extra = (pos > 0 ? seg.query(0, pos-1) : 0);
        int ans = (1 + extra) % MOD;
        // std::cout << val << " " << pos << " " << ans << "\n";
        seg.update(pos, ans);
    }

    std::cout << seg.query(0, n-1) << "\n";
}