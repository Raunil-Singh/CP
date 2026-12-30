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
    int n; cin >> n;
    string a, b;
    cin >> a >> b;
    int ans = 0;
    int last = -1;
    for(int i = 0 ; i<n ; i++) if(a[i] != b[i]) last = i;
    
    // cout << last << " #\n";

    int curr = a[last];
    for(int i = 0 ; i<=last ; i++) if(a[last] == a[i]) ans++;
    curr = '0' + '1' - curr;
    for(int i = last ; i>=0 ; i--) {
        if(curr != b[i]) {
            ans += i+1;
            curr = '0' + '1' - curr;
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
    // cout << scientific;
    cout << setprecision(10);

    preprocessing();

    int t{1};
    cin >> t; // Update me!
    for(int i{1} ; i<=t ; i++)
        solve(i);

    return 0;
}