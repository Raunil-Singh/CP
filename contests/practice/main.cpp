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

struct dsu {
    vi par;
    vi sze;
    int g;
    int tot;
    int failing;
    dsu(int a, int b) : par(a+b), sze(a+b, 1), g(gcd(a, b)), tot(a+b) {
        for(int i = 0 ; i<a+b ; i++) par[i] = i;
        failing = g-1;
    }
    int find(int x) {
        return par[x] = (x == par[x] ? x : find(par[x]));
    }
    bool unite(int a, int b) {
        int pa = find(a), pb = find(b);
        if(pa == pb) return true;
        if(sze[pa] + sze[pb] == tot/g) {
            if(failing) {
                failing--;
            } else return false;
        }
        if(sze[pa] < sze[pb]) swap(pa, pb);
        sze[pa] += sze[pb];
        par[pb] = pa;
        return true;
    }
};

void solve(int tc_no) {
    int n, m;
    cin >> n >> m;
    dsu d(n, m);
    for(int i = 0 ; i<2*lcm(n, m) ; i++) {
        // cout << "Trying " << i%n << " -- " << i%m << "\n"; 
        if(!d.unite(i%n, i%m + n)) break;
    }
    vi character(gcd(n, m), 'a');
    map<int, vi> mpp;
    for(int i = 0 ; i<n+m ; i++) mpp[d.find(i)].push_back(i);

    string a(n, '-'), b(m, '-');

    int g = gcd(n, m);
    for(auto [root, nodes] : mpp) {
        // cout << root << " => ";
        // for(int t : nodes) cout << t << " "; cout << "\n";
        char curr = '-';
        if(root < n) {
            curr = (character[root%g]++);
            // assert if needed
        } else {
            curr = (character[(root - n)%g]++);
            // assert if needed
        }
        for(int i : nodes) {
            if(i < n) a[i] = curr;
            else b[i-n] = curr;
        }
    }

    cout << a << "\n" << b << "\n";
    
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