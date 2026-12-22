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
    vi a(n); inp(a);
    vi d(n-2); inp(d);

    vi k(n-1);
    for(int i = 1 ; i<n-1 ; i++) k[i] = k[i-1] + d[i-1];
    for(int i = 1 ; i<n-1 ; i++) k[i] += k[i-1];

    vi res(n);

    auto build = [&](int x)->int {
        set<int> seen;
        res[0] = 0;
        for(int i = 1 ; i<n ; i++) {
            if(seen.find(x*i + k[i-1]) == seen.end()) {
                res[i] = x*i + k[i-1];
                seen.insert(x*i + k[i-1]);
            } else return false;
        }
        return *max_element(all(res)) - *min_element(all(res));
    };

    auto ternary_search = [&](long long l, long long r) -> long long {
        while (r - l > 2) {
            long long m1 = l + (r - l) / 3;
            long long m2 = r - (r - l) / 3;

            if (build(m1) <= build(m2))
                r = m2 - 1;
            else
                l = m1 + 1;
        }

        long long ans = l;
        for (long long x = l; x <= r; x++)
            if (build(x) < build(ans))
                ans = x;

        return ans;
    };

    int x = ternary_search(-10*n, 10*n);

    if(x < -4*n || x > 4*n) x++;
    else {
        int mn = *min_element(all(res));
        int del = 1 - mn;
        for(int num : res) cout << del + num << " ";
        cout << "\n";
    }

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