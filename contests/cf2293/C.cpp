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
    int n;
    cin >> n;
    vi a(n);
    inp(a);

    map<int, int> mpp;
    int left = 0;
    int ans = 0;
    queue<int> q;
    for(int i = 0 ; i<n ; i++) {
        while(mpp.size()+1 < q.size()) {
            q.pop();
            if(!q.empty()) {
                mpp[q.front()]--;
                if(mpp[q.front()] == 0) mpp.erase(q.front());
            }
        }
        if(!q.empty()) {
            if(q.front() == a[i]) ans++;
            if(mpp.find(a[i]) != mpp.end()) ans++;
        }
        q.push(a[i]);
        if(q.size() != 1) mpp[a[i]]++;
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
    cin >> t; // Update me!
    for(int i{1} ; i<=t ; i++)
        solve(i);

    return 0;
}