#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) x.begin(), x.end()

void solve() {
    int n;
    cin >> n;
    vector<int> v(n);
    for(int &x : v) cin >> x;

    vector<vector<bool>> present(n+1, vector<bool>(n+1));

    for(int win = 1 ; win <= n ; win++) {
        unordered_map<int, int> mpp;
        for(int i = 0 ; i<win-1 ; i++) mpp[v[i]]++;
        int sum = win-1;
        for(int i = win-1 ; i<n ; i++) {
            mpp[v[i]]++;
            sum++;
            while(sum > win) {
                mpp[v[i-win]]--;
                if(mpp[v[i-win]] == 0) mpp.erase(v[i-win]);
                sum--;
            }
            if(mpp.size() == win && mpp.rbegin()->first - mpp.begin()->first + 1 == win)
                present[mpp.begin()->first][win] = true;
        }
    }

    int ans = 0;
    for(int start = 1 ; start <= n ; start++) {
        for(int len = 1 ; start + 2*len - 1 <= n ; len++) {
            if(present[start][len] && present[start+len][len]) ans = max(ans, len);
        }
    }

    cout << ans << "\n";
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t = 1;
    cin >> t;
    while(t--) solve();

    return 0;
}