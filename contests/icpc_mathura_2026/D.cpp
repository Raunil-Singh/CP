#include <algorithm>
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
    vi x(n+1), h(n+1);
    x[0] = -inf;
    for(int i = 1 ; i<=n ; i++) cin >> x[i];
    for(int i = 1 ; i<=n ; i++) cin >> h[i];
    stack<pair<int, int>> buildings;

    vi ans(n+1, 0);
    for(int i = 1 ; i<=n ; i++) {

        // cout << "#" << i << " : \n";

        while(!buildings.empty() && h[buildings.top().first] < h[i]) buildings.pop();

        if(buildings.empty()) {
            int pos = lower_bound(all(x), x[i]-h[i]) - x.begin();
            pos--;
            ans[i] = ans[pos] + 1;
            int rng = x[i] + h[i];
            buildings.push({i, rng});
        } else {
            if(buildings.top().second >= x[i]) ans[i] = ans[i-1];
            else {
                int pos = lower_bound(all(x), x[i]-h[i]) - x.begin();
                pos--;
                // cout << "Pos : " << pos << "\n";
                ans[i] = ans[pos] + 1;
                buildings.push({i, x[i]+h[i]});
            }
        }

        cout << ans[i] << " ";
    }
    cout << "\n";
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