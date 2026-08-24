#include <algorithm>
#include <bits/stdc++.h>
using namespace std;

#define int long long

void solve() {
    int n;
    cin >> n;
    vector<int> v(n);
    for(int &x : v) cin >> x;
    int m = *min_element(v.begin(), v.end());
    int M = *max_element(v.begin(), v.end());
    cout << M - m + 1 << "\n";
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t = 1;
    cin >> t;
    while(t--) solve();

    return 0;
}