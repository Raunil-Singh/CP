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
    string s;
    cin >> s;
    vpii v;
    int cnt = 0;
    char curr = -1;
    for(char c : s) {
        if(curr == c) {
            cnt++;
        } else {
            if(curr != -1) v.push_back({curr, cnt});
            curr = c;
            cnt = 1;
        }
    }
    v.push_back({curr, cnt});
    // for(auto [x, y] : v) cout << x << " " << y << "\n";
    int ans = 0;
    int n = v.size();
    if(n%2 == 0) {
        cout << "0\n";
        return;
    }
    for(int i = 0 ; i<n-i-1 ; i++) {
        if(v[i].first != v[n-i-1].first || 
            v[i].second + v[n-i-1].second < 3) {
            cout << "0\n";
            return;
        }
    }
    cout << (v[n/2].second+1 >= 3 ? v[n/2].second+1 : 0) << "\n";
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