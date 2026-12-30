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

template<typename S, S (*op)(S, S), S (*e)()>
class segtree {
  public:
    segtree(const vector<S> &inp) {
        n = inp.size();
        while((1LL<<lg) < n) lg++;
        sze = (1LL<<lg);
        d.assign(sze*2, e());
        for(int i = 0 ; i<n ; i++) d[sze+i] = inp[i];
        for(int i = sze-1 ; i>0 ; i--) update(i);
    }
    void set(int x, S val) {
        d[x += sze] = val;
        while(x>1) {
            x>>=1;
            update(x);
        }
    }
    S get(int x) {
        return d[x + sze];
    }
    S query(int l, int r) {
        l += sze; r += sze;
        S sml = e(), smr = e();
        while(l<r) {
            if(l&1) sml = op(sml, d[l++]);
            if(r&1) smr = op(d[--r], smr);
            l >>= 1; r >>= 1;
        }
        return op(sml, smr);
    }
  private:
    vector<S> d;
    int n {}, sze {}, lg {};
    void update(int k) { d[k] = op(d[2*k], d[2*k+1]); }
};

int op1(int a, int b) { return a+b; }
int e1() { return 0; } 

void solve(int tc_no) {
    int n, q;
    cin >> n >> q;
    vi vals(n); inp(vals);
    vvi adj(n+1);
    for(int i = 1 ; i<n ; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vi given;
    vi tin(n+1), tout(n+1);
    int time = 0;
    auto dfs = [&](auto && self, int prev, int curr) -> void {
        tin[curr] = time++;
        given.push_back(vals[curr-1]);
        for(int next : adj[curr]) if(next!=prev) self(self, curr, next);
        tout[curr] = time++;
        given.push_back(-vals[curr-1]);
    };
    dfs(dfs, 0, 1);
    segtree<int, op1, e1> seg(given);

    while(q--) {
        int choice;
        cin >> choice;
        if(choice == 1) {
            int s, x;
            cin >> s >> x;
            seg.set(tin[s], x);
            seg.set(tout[s], -x);
        } else {
            int s;
            cin >> s;
            cout << seg.query(0, tin[s]+1) << "\n";
        }
    }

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
    // cin >> t; // Update me!
    for(int i{1} ; i<=t ; i++)
        solve(i);

    return 0;
}