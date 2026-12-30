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

vi primes, spf;

void Sieve(int n) {
    spf.assign(n+1, 0);
    primes.clear();

    for(int i = 2 ; i<=n ; i++) {
        if(spf[i] == 0) {
            spf[i] = i;
            primes.push_back(i);
        }
        for(int p : primes) {
            if(p > spf[i] || p*i > n) break;
            spf[p*i] = p;
            if(i % p == 0) break;
        }
    }
}

void preprocessing() {
    Sieve(1'000'000);
}

void solve(int tc_no) {
    int n;
    cin >> n;
    vi a(n), b(n);
    inp(a); inp(b);

    int ans = 0;

    map<int, int> deficit;
    map<int, int> extra;

    for(int i = 0 ; i<n ; i++) {
        int g = gcd(a[i], b[i]);
        a[i] /= g; b[i] /= g;
    
        while(b[i] > 1) {
            int x = spf[b[i]];
            int cnt = 0;
            while(b[i] % x == 0) { cnt++; b[i] /= x; }
            if(extra.find(x) != extra.end()) {
                int k = extra[x];
                int m = min(k, cnt);
                cnt -= m;
                k -= m;
                if(k == 0) extra.erase(x);
                else extra[x] = k;
            }
            if(cnt) deficit[x] += cnt;
        }
    
        while(a[i] > 1) {
            int x = spf[a[i]];
            int cnt = 0;
            while(a[i] % x == 0) { cnt++; a[i] /= x; }
            if(deficit.find(x) != deficit.end()) {
                int k = deficit[x];
                int m = min(k, cnt);
                cnt -= m;
                k -= m;
                if(k == 0) deficit.erase(x);
                else deficit[x] = k;
            }
            if(cnt) extra[x] += cnt;
        }

        // cout <<  i << " : " << "\n";
        // for(auto [x, y] : extra) cout << "(" << x << "," << y << ") "; cout << "#\n";
        // for(auto [x, y] : deficit) cout << "(" << x << "," << -y << ") "; cout << "#\n";
    
        if(!extra.empty()) ans++;
        if(!deficit.empty()) ans++;
    }

    if(extra.empty() && deficit.empty()) cout << ans << "\n";
    else cout << "-1\n";
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    // cout << fixed;
    // cout << scientific;
    cout << setprecision(10);

    preprocessing();

    int t{1};
    cin >> t; // Update me!
    for(int i{1} ; i<=t ; i++)
        solve(i);

    return 0;
}