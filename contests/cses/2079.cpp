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

void solve(int tc_no) {
    int n;
    cin >> n;
    vvi adj(n+1);
    for(int i = 1 ; i<n ; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vi sze(n+1);

    auto find_sze = [&](auto &&self, int prev, int curr) -> void {
        sze[curr] = 1;
        for(int next : adj[curr]) {
            if(prev == next) continue;
            self(self, curr, next);
            sze[curr] += sze[next];
        }
        // cout << curr << " => " << sze[curr] << "\n";
    };
    find_sze(find_sze, 0, 1);

    int prev = 0, curr = 1;
    while(true) {
        int up_next = curr;
        for(int next : adj[curr]) {
            if(next == prev) continue;
            if(sze[next] * 2 > n) {
                up_next = next;
                break;
            }
        }
        // cout << curr << " **\n";
        if(up_next == curr) break;
        prev = curr;
        curr = up_next;
    }
    cout << curr << "\n";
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