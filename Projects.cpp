#include <vector>
#include <iostream>
#include <map>
#include <algorithm>

#define int long long

signed main() {
    int n;
    std::cin >> n;
    std::vector<std::pair<int, int>> vp(n);

    std::map<std::pair<int, int>, int> cst;

    for(int i = 0 ; i<n ; i++) {
        int a, b, c;
        std::cin >> a >> b >> c;
        vp[i] = {b, a};
        cst[vp[i]] = std::max(cst[vp[i]], c);
    }

    std::sort(vp.begin(), vp.end());

    std::map<int, int> tot;

    tot[0] = 0;

    for(auto [en, st] : vp) {
        int ans = (tot.rbegin()->second);
        auto itr = tot.upper_bound(st-1);
        itr--;
        ans = std::max(ans, itr->second + cst[{en, st}]);
        tot[en] = ans;
    }

    std::cout << tot.rbegin()->second << "\n";

}