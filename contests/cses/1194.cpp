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
    vvi visited(n, vi(m, false));
    vector<string> gr(n); inp(gr);
    queue<pii> q;
    int sx, sy;
    for(int i = 0 ; i<n ; i++) {
        for(int j = 0 ; j<m ; j++) {
            if(gr[i][j] == 'M') {
                visited[i][j] = true;
                gr[i][j] = '.';
                q.push({i, j});
            }
            if(gr[i][j] == 'A') { sx = i; sy = j; }
        }
    }
    queue<pii> q2;
    q2.push({sx, sy});
    for(int len = 1 ; !q.empty() || !q2.empty() ; len++) {
        int _ = q.size();
        while(_--) {
            auto [x, y] = q.front(); q.pop();
            if(x+1<n && !visited[x+1][y] && gr[x+1][y] != '#') {
                q.push({x+1, y});
                visited[x+1][y] = true;
            } if(x-1>=0 && !visited[x-1][y] && gr[x-1][y] != '#') {
                q.push({x-1, y});
                visited[x-1][y] = true;
            } if(y+1<m && !visited[x][y+1] && gr[x][y+1] != '#') {
                q.push({x, y+1});
                visited[x][y+1] = true;
            } if(y-1>=0 && !visited[x][y-1] && gr[x][y-1] != '#') {
                q.push({x, y-1});
                visited[x][y-1] = true;
            }
        }
        int __ = q2.size();
        while(__--) {
            auto [x, y] = q2.front(); q2.pop();
            if(x+1<n && !visited[x+1][y] && gr[x+1][y] == '.') {
                q2.push({x+1, y});
                gr[x+1][y] = 'D';
            } if(x-1>=0 && !visited[x-1][y] && gr[x-1][y] == '.') {
                q2.push({x-1, y});
                gr[x-1][y] = 'U';
            } if(y+1<m && !visited[x][y+1] && gr[x][y+1] == '.') {
                q2.push({x, y+1});
                gr[x][y+1] = 'R';
            } if(y-1>=0 && !visited[x][y-1] && gr[x][y-1] == '.') {
                q2.push({x, y-1});
                gr[x][y-1] = 'L';
            }
        }
        // cout << len << " => " << q.size() << ' ' << q2.size() << "\n";
    }


    // for(auto t : gr) cout << t << "\n";

    sx = -1; sy = -1;
    for(int i = 0 ; i<n ; i++) {
        if(gr[i][0] != '.' && gr[i][0] != '#') { sx = i; sy = 0; }
        else if(gr[i][m-1] != '.' && gr[i][m-1] != '#') { sx = i; sy = m-1; }
    }
    for(int j = 0 ; j<m ; j++) {
        if(gr[0][j] != '.' && gr[0][j] != '#') { sx = 0; sy = j; }
        else if(gr[n-1][j] != '.' && gr[n-1][j] != '#') { sx = n-1; sy = j; }
    }

    if(sx == -1) {
        cout << "NO\n";
        return;
    }

    cout << "YES\n";
    
    string moves;
    while(gr[sx][sy] != 'A') {
        moves.push_back(gr[sx][sy]);
        switch(gr[sx][sy]) {
            case 'D' : sx--; break;
            case 'U' : sx++; break;
            case 'L' : sy++; break;
            case 'R' : sy--; break;
        }
    }

    reverse(all(moves));
    cout << moves.size() << "\n" << moves << "\n";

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