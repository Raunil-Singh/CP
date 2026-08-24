#include <algorithm>
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) x.begin(), x.end()

void solve() {
    int n, k;
    cin >> n >> k;
    vector<int> v(n);
    for(int &x : v) cin >> x;

    sort(all(v));

    v.push_back(INT_MAX);

    function<bool(int, int)> check = [&](int left, int right) -> bool {
        map<int, int> mpp;
        for(int i = left ; i<=right ; i++) mpp[v[i]]++;
        if(mpp.size() >= 2) {
            return true;
        }
        return mpp.begin()->second % 2 == 0;
    };

    bool flag = false;
    int pos = 0;
    for(int i = 1 ; i<=n ; i++) {
        if(v[i] - v[i-1] > k) {
            flag = (flag || check(pos, i-1));
            pos = i;
        }
    }

    cout << (flag ? "YES\n" : "NO\n");
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t = 1;
    cin >> t;
    while(t--) solve();

    return 0;
}