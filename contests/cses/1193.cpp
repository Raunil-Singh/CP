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
    int n, m;
    cin >> n >> m;
    vector<string> gr(n); inp(gr);
    int sx = -1, sy = -1;
    int ex = -1, ey = -1;
    for(int i = 0 ; i<n ; i++) {
        for(int j = 0 ; j<m ; j++) {
            if(gr[i][j] == 'A') {
                sx = i; sy = j;
            } else if(gr[i][j] == 'B') {
                ex = i; ey = j;
            }
        }
    }

    gr[ex][ey] = '.';
    
    queue<pii> q;
    q.push({sx, sy});

    while(!q.empty()) {
        auto [x, y] = q.front(); q.pop();
        if(x+1<n && gr[x+1][y] == '.') {
            gr[x+1][y] = 'D';
            q.push({x+1, y});
        } if(x-1>=0 && gr[x-1][y] == '.') {
            gr[x-1][y] = 'U';
            q.push({x-1, y});
        } if(y+1<m && gr[x][y+1] == '.') {
            gr[x][y+1] = 'R';
            q.push({x, y+1});
        } if(y-1>=0 && gr[x][y-1] == '.') {
            gr[x][y-1] = 'L';
            q.push({x, y-1});
        }
    }
    if(gr[ex][ey] == '.') cout << "NO\n";
    else {
        cout << "YES\n";
        string dir;
        while(ex != sx || ey != sy) {
            dir.push_back(gr[ex][ey]);
            switch(gr[ex][ey]) {
                case 'D' : ex--; break;
                case 'U' : ex++; break;
                case 'R' : ey--; break;
                case 'L' : ey++; break;
            }
        }
        reverse(all(dir));
        cout << dir.length() << "\n" << dir << "\n";
    }

    // for(auto t : gr) cout << t << "\n";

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
    // cin >> t; // Update me!
    for(int i{1} ; i<=t ; i++)
        solve(i);

    return 0;
}