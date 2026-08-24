#include <vector>
#include <map>
#include <iostream>

int main() {
    int n;
    std::cin >> n;
    std::vector<std::string> inp(n);
    for(auto &x : inp) std::cin >> x;
    
    std::string result;

    std::vector<std::vector<bool>> seen(n+1, std::vector<bool>(n+1));
    std::map<char, std::vector<std::pair<int, int>>> mpp;
    
    mpp[inp[0][0]].push_back({0,0});

    while(!seen[n-1][n-1]) {
        std::vector<std::pair<int,int>> vec = std::move(mpp.begin()->second);
        result.push_back(mpp.begin()->first);
        mpp.clear();
        for(auto [x, y] : vec) {
            if(seen[x][y]) continue;
            seen[x][y] = true;
            if(x+1 < n) mpp[inp[x+1][y]].push_back({x+1, y});
            if(y+1 < n) mpp[inp[x][y+1]].push_back({x, y+1});
        }
    }

    std::cout << result << "\n";

}