#include <vector>
#include <iostream>
#include <string>

int main() {
    int n;
    std::cin >> n;
    std::vector<std::string> grid(n);
    for(auto &x : grid) std::cin >> x;
    std::vector<std::vector<int>> paths(n+1, std::vector<int>(n+1));
    paths[1][1] = (grid[0][0] != '*');

    for(int x = 1 ; x <= n ; x++) {
        for(int y = 1 ; y <= n ; y++) {
            if(grid[x-1][y-1] == '*') continue;
            paths[x][y] = (paths[x][y] + paths[x-1][y]) % 1'000'000'007;
            paths[x][y] = (paths[x][y] + paths[x][y-1]) % 1'000'000'007;
        }
    }

    std::cout << paths[n][n] << "\n";
}