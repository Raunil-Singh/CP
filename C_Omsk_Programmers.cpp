#include <algorithm>
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) x.begin(), x.end()

void solve() {
    int a, b, x;
    cin >> a >> b >> x;
    int moves = 0;
    int ans = INT_MAX;
    while(a != b) {
        if(a < b) swap(a, b);
        ans = min(ans, moves + a - b);
        a /= x;
        moves++;
    }
    ans = min(ans, moves);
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