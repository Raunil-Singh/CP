#include <algorithm>
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) x.begin(), x.end()

void solve() {
    int n, k;
    cin >> n >> k;
    string s; cin >> s;
    vector<int> cnt(k);
    for(int i = 0 ; i<n ; i++) {
        if(s[i] == '1') cnt[i%k]++;
    }
    for(int x : cnt) {
        if(x&1) {
            cout << "NO\n";
            return;
        }
    }
    cout << "YES\n";
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t = 1;
    cin >> t;
    while(t--) solve();

    return 0;
}