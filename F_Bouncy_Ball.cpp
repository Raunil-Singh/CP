#include <iostream>
#include <vector>

void solve() {
    long long n, m, i1, j1, i2, j2;
    std::cin >> n >> m >> i1 >> j1 >> i2 >> j2;
    std::string s;
    std::cin >> s;

    std::vector<std::vector<int>> cnt(n+1, std::vector<int>(m+1));

    int bounces = 0;
    int x = i1, y = j1;
    while(cnt[x][y] <= 4) {
        int old_x = x;
        int old_y = y;
        if(x == i2 && y == j2) {
            std::cout << bounces << "\n";
            return;
        }
        cnt[x][y]++;
        bool bounce = false;
        if(s[0] == 'D') {
            if(x + 1 <= n) x++;
            else {
                bounce = true;
                s[0] = 'U';
            }
        } else {
            if(x - 1 >= 1) x--;
            else {
                bounce = true;
                s[0] = 'D';
            }
        }
        if(s[1] == 'R') {
            if(y + 1 <= m) y++;
            else {
                bounce = true;
                s[1] = 'L';
            }
        } else {
            if(y - 1 >= 1) y--;
            else {
                bounce = true;
                s[1] = 'R';
            }
        }
        if(bounce) {
            bounces++;
            x = old_x;
            y = old_y;
        }
    }

    std::cout << "-1\n";

}

int main() {
    int t;
    std::cin >> t;
    while(t--) {
        solve();
    }
    return 0;
}