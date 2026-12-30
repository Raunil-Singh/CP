#include <bits/stdc++.h>
using namespace std;

#define inp(x) for(auto &loop_variable_temporary : x) cin >> loop_variable_temporary;
#define int long long // upto 9.2 * (10^18)
#define vi vector<int>
#define vpii vector<pair<int, int>>
#define vvpii vector<vector<pair<int, int>>>
#define pii pair<int, int>
#define vvi vector<vector<int>>
#define all(x) x.begin(), x.end()

mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

const long double eps = 1e-12;
constexpr int MOD = 998244353;
constexpr int inf = 1LL<<60;

void preprocessing() {
}

template <typename S, S (*op)(S, S), S (*e)()>
class segtree {
  public:
    segtree(const vector<S> & inp) {
        n = inp.size();
        while((1LL<<lg) < n) lg++;
        sze = (1LL<<lg);
        d.assign(sze*2, e());
        for(int i = 0 ; i<n ; i++) d[sze + i] = inp[i];
        for(int i = sze-1 ; i>=0 ; i--) update(i); 
    }
    void set(int p, S val) {
        d[p += sze] = val;
        while(p>1) update(p>>=1);
    }
    S get(int p) { return d[p + sze]; }
    S query(int l, int r) {
        S sml = e(), smr = e();
        l += sze; r += sze;
        while(l<r) {
            if(l&1) sml = op(sml, d[l++]);
            if(r&1) smr = op(d[--r], smr);
            l>>=1; r>>=1;
        }
        return op(sml, smr);
    }
  private:
    vector<S> d;
    int n {}, lg {}, sze {};
    void update(int k) { d[k] = op(d[2*k], d[2*k+1]); }
};

int op(int a, int b) { return (a+b) % MOD; }
int e() { return 0; }

void solve(int tc_no) {
    int n;
    cin >> n;
    vpii vp(n);
    for(auto & [a, b] : vp) cin >> a >> b;
    sort(all(vp));

    vvpii groups;
    int l = -1;
    for(auto x : vp) {
        if(l < x.first) groups.push_back({x});
        else groups.back().push_back(x);
        l = max(l, x.second);
    }

    segtree<int, op, e> seg(vi(2*n+10, 0));

    int ans = 1;
    for(auto g : groups) {
        int left = g[0].first;
        sort(all(g), [](auto a, auto b) { return a.second < b.second; });
        for(auto [a, b] : g) {
            seg.set(b, (1 + seg.query(left, a) + seg.get(b)) % MOD);
        }
        (ans *= seg.query(left, g.back().second+1)) %= MOD;
    }
    cout << ans << "\n";
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    // cout << fixed;
    // cout << scientific;
    cout << setprecision(10);

    preprocessing();

    int t{1};
    cin >> t; // Update me!
    for(int i{1} ; i<=t ; i++)
        solve(i);

    return 0;
}