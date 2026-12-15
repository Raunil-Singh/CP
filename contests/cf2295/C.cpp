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
    int n, x;
    cin >> n >> x;
    bool flag =  true;
    int prev = INT_MIN;
    string ops(n, 'A');
    for(int i = 0 ; i<n ; i++) {
        int num;
        cin >> num;
        if(!flag) continue;
        vpii op;
        if(num >= prev) op.push_back({num, '-'});
        if(num * x >= prev) op.push_back({num*x, '*'});
        if(num + x >= prev) op.push_back({num+x, '+'});
        if(op.size() == 0) flag = false;
        else {
            sort(all(op));
            prev = op[0].first;
            ops[i] = op[0].second;
        }
    }
    if(ops.back() == 'A') {
        cout << "-1\n";
    } else cout << ops << "\n";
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