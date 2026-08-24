#include <iostream>
#include <vector>

std::vector<std::pair<int, int>> process(const std::string &s) {
    int prev = -1;
    std::vector<std::pair<int, int>> result;

    for(int i = 0 ; i<=s.length() ; i++) {
        if(s[i] != '1') {
            if(prev < i-1) {
                result.push_back({prev+1, i-1-prev});
            }
            prev = i;
        }
    }

    return result;
}

void solve() {
    int n;
    std::cin >> n;
    std::string s1, s2;
    std::cin >> s1 >> s2;

    if(s1[0] != s2[0] || s1[n-1] != s2[n-1]) {
        std::cout << "-1\n";
        return;
    }

    std::vector<std::pair<int, int>> v1 = process(s1), v2 = process(s2);

    if(v1.size() != v2.size()) {
        std::cout << "-1\n";
        return;
    }

    long long ans = 0;
    for(int i = v1.size()-1 ; i>=0 ; i--) {
        long long st1 = v1[i].first, en1 = static_cast<long long>(v1[i].first) + static_cast<long long>(v1[i].second) - 1LL;
        long long st2 = v2[i].first, en2 = static_cast<long long>(v2[i].first) + static_cast<long long>(v2[i].second) - 1LL;
        ans += std::max(en1, en2) - std::min(st1, st2) + 1;
        int mxst = std::max(st1, st2), mnen = std::min(en1, en2);
        if(mxst <= mnen) ans -= mnen - mxst + 1;
        else ans += mxst - mnen - 1;
    }

    std::cout << ans << "\n";

}

int main() {
    int t;
    std::cin >> t;
    while(t--) solve();
    return 0;
}