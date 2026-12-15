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

void solve(int tc_no) {
    int n, m;
    cin >> n >> m;
    vector<string> gr(n); inp(gr);

    int ans = 0;
    queue<pii> q;
    for(int i = 0 ; i<n ; i++) {
        for(int j = 0 ; j<m ; j++) {
            if(gr[i][j] == '#') continue;
            ans++;
            // cout << i << " " << j << "\n";
            q.push({i, j});
            while(!q.empty()) {
                auto [x, y] = q.front(); q.pop();
                if(gr[x][y] == '#') continue;
                gr[x][y] = '#';
                if(x-1 >= 0) q.push({x-1, y});
                if(y-1 >= 0) q.push({x, y-1});
                if(x+1 <  n) q.push({x+1, y});
                if(y+1 <  m) q.push({x, y+1});
            }
            // for(auto t : gr) cout << t << "\n";
        }
    }
    cout << ans << "\n";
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