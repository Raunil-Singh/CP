#include <bits/stdc++.h>
using namespace std;

#define inp(x) for(auto &loop_variable_temporary : x) cin >> loop_variable_temporary;
#define int long long // upto 9.2 * (10^18)
#define vi vector<int>
#define vpii vector<pair<int, int>>
#define pii pair<int, int>
#define vvi vector<vector<int>>
#define all(x) x.begin(), x.end()

mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

const long double eps = 1e-12;
constexpr int MOD = 998244353;

void preprocessing() {
}

struct dsu {
    vector<int> par;
    vector<int> sze;
    dsu(int n) : par(n+1), sze(n+1, 1) {
        sze[0] = 0;
        for(int i = 1 ; i<=n ; i++) par[i] = i;
    }
    int find(int x) {
        if(x == par[x]) return x;
        else return par[x] = find(par[x]);
    }
    void unite(int a, int b) {
        int pa = find(a), pb = find(b);
        if(pa == pb) return;
        if(sze[pa] < sze[pb]) swap(pa, pb);
        par[pb] = pa;
        sze[pa] += sze[pb];
    }
};

void solve(int tc_no) {
    int n, m;
    cin >> n >> m;
    dsu d(n);
    for(int i = 0 ; i<m ; i++) {
        int a, b;
        cin >> a >> b;
        d.unite(a, b);
    }
    for(int i = 0 ; i<=n ; i++) d.find(i);
    vi temp = d.par;
    swap(temp.back(), temp.front());
    temp.pop_back();
    sort(all(temp));
    temp.erase(unique(all(temp)), temp.end());
    int a = temp[0];
    cout << (int)temp.size()-1 << "\n";
    for(int i = 1 ; i<temp.size() ; i++) cout << a << " " << temp[i] << "\n";
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    // cout << fixed;
    cout << setprecision(10);

    preprocessing();

    int t{1};
    // cin >> t; // Update me!
    for(int i{1} ; i<=t ; i++)
        solve(i);

    return 0;
}