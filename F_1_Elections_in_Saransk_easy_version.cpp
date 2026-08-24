#include <algorithm>
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) x.begin(), x.end()

vector<int> spf(1'000'000, 0);

#define MOD 1'000'000'007

void sieve() {
    for(int i = 2 ; i < 1'000'000 ; i++) {
        if(spf[i] != 0) continue;
        spf[i] = i;
        for(int j = i*i ; j<1'000'000 ; j += i) {
            if(spf[j] == 0) spf[j] = i;
        }
    }
    spf[1] = 1;
}

void solve() {
    int n, k;
    cin >> n >> k;
    vector<int> v(n);
    for(int &x : v) cin >> x;

    map<int, int> mpp;
    for(int x : v) {
        int pr = -1, cnt = 0;
        while(x > 1) {
            if(spf[x] == pr) cnt++;
            else {
                mpp[pr] += cnt;
                cnt = 1;
                pr = spf[x];
            }
            x /= spf[x];
        }
        mpp[pr] += cnt;
    }

    int ans = 1;
    for(auto [a, b] : mpp) {
        if(a <= 1) continue;
        ans = (ans * (b+1)) % MOD;
    }

    cout << ans << "\n";

}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    sieve();
    int t = 1;
    cin >> t;
    while(t--) solve();

    return 0;
}