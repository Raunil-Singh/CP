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
    int n, x;
    cin >> n >> x;
    vi a(n); inp(a);

    for(int i = 1 ; i<n ; i++) a[i] = max(a[i], a[i-1]);

    for(int i = 0 ; i<n ; i++) {
        int ans = 0;
        for(int j = -1 ; j<=i ; j++) {
            int sum = 0;
            for(int k = 0 ; k<=j ; k++) sum += a[k];
            int prev = x;
            if(j>=0 && a[j] > x) { sum += a[j]; prev = a[j]; }
            else sum += x;
            for(int t = j+1 ; t<=i ; t++) {
                sum += max(prev, a[t]);
            }
            ans = max(ans, sum);
        }
        cout << ans << " ";
    }
    cout << "\n";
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
    cin >> t; // Update me!
    for(int i{1} ; i<=t ; i++)
        solve(i);

    return 0;
}