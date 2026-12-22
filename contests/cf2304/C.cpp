#include <bits/stdc++.h>
#include <numeric>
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

vi recur;

bool dfs(int ind, int tar, int val) {
    if(ind == 0) return accumulate(all(recur), 0LL) == tar;
    recur.push_back(val);
    while(recur.back() < tar) {
        if(dfs(ind-1, tar, val+1)) return true;
        recur.back()++;
    }
    recur.pop_back();
    return false;
}

void solve(int tc_no) {
    int n, s;
    cin >> n >> s;
    if(n*(n+1)/2 > s) {
        cout << "-1\n";
        return;
    }

    while(n) {
        int t = s - (n-1)*(n-2)/2 - (n-2);
        int a = -1;
        if(t % n != 0) a = t/n;
        else a = t/n - 1;
        int l = s - (n-1)*(n-2)/2 - a*(n-1);
        s -= a;
        n--;
        cout << a << " ";
    }
    cout << "\n";

    // for(int i = 0 ; i<n-1 ; i++) cout << a + i << " "; cout << l << "\n";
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