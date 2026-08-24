#include <bits/stdc++.h>
using namespace std;

#define int long long

int block_count(int r, int d) {
    int l = 0, h = r+1;
    while(l+1 < h) {
        int mid = (l+h)/2;
        if(mid*mid + d*d <= r*r) l = mid;
        else h = mid;
    }
    return l;
}

signed main() {
    int n;
    cin >> n;
    vector<vector<int>> v(n, vector<int>(3));
    for(auto &x : v) {
        for(auto &y : x) cin >> y;
    }

    vector<map<int, pair<int, int>>> vmp(n);

    int ans = 0;

    if(n >= 1)
    for(int i = 0 ; i<n ; i++) {
        int x = v[i][0], y = v[i][1], r = v[i][2];
        for(int lvl = -r ; lvl <= r - 1 ; lvl++) {
            int bc = min(block_count(r, lvl), block_count(r, lvl+1));
            if(bc) vmp[i][y + lvl] = {x - bc, x + bc - 1};
            ans += bc * 2;
        }
    }

    if(n >= 2)
    for(int i = 0 ; i<n ; i++) {
        for(int j = i+1 ; j<n ; j++) {
            for(auto itr = vmp[i].begin() ; itr != vmp[i].end() ; itr++) {
                if(vmp[j].find(itr->first) == vmp[j].end()) continue;
                int left = max(itr->second.first, vmp[j][itr->first].first);
                int right = min(itr->second.second, vmp[j][itr->first].second);
                ans -= max(right - left + 1, (int)0);
            }
        }
    }

    if(n == 3)
    for(auto itr = vmp[0].begin() ; itr != vmp[0].end() ; itr++) {
        if(vmp[1].find(itr->first) == vmp[1].end() || vmp[2].find(itr->first) == vmp[2].end()) continue;
        int left = max(itr->second.first, max(vmp[1][itr->first].first, vmp[2][itr->first].first));
        int right = min(itr->second.second, min(vmp[1][itr->first].second, vmp[2][itr->first].second));
        ans += max(right - left + 1, (int)0);
    }

    cout << ans << "\n";
}