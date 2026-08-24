#include <iostream>
#include <vector>
#include <algorithm>

class dsu {
    std::vector<int> par;
public:
    dsu(int n) : par(n) {
        for(int i = 0 ; i<n ; i++) par[i] = i;
    }
    
    int find(int x) {
        return par[x] = (par[x] == x ? x : find(par[x]));
    }
    
    void unite(int a, int b) {
        int pa = find(a), pb = find(b);
        par[pb] = pa;
    }
};

int main() {
    int n;
    std::cin >> n;
    std::vector<int> h(n);
    for(auto &x : h) std::cin >> x;

    if(n == 1) {
        std::cout << "1\n";
        return 0;
    }

    std::vector<int> answer(n, -1);
    dsu ds(n);

    std::vector<std::pair<int, int>> ordering(n);
    for(int i = 0 ; i<n ; i++) ordering[i] = {h[i], i};

    std::sort(ordering.begin(), ordering.end());

    for(auto [val, pos] : ordering) {
        if(pos > 0) {
            if(answer[pos-1] != -1) {
                answer[pos] = std::max(answer[pos], answer[ds.find(pos-1)] + (h[pos] != h[ds.find(pos-1)]));
                ds.unite(pos, pos-1);
            } else answer[pos] = std::max(answer[pos], 1);
        }
        if(pos < n-1) {
            if(answer[pos+1] != -1) {
                answer[pos] = std::max(answer[pos], answer[ds.find(pos+1)] + (h[pos] != h[ds.find(pos+1)]));
                ds.unite(pos, pos+1);
            } else answer[pos] = std::max(answer[pos], 1);
        }
    }

    std::cout << answer[ds.find(0)] << "\n";
}