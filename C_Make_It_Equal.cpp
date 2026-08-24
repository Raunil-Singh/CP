#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>

constexpr long long max_height = 2'000'00;

int main() {
    long long n, k;
    std::cin >> n >> k;
    std::vector<long long> v(max_height+2);

    int min_h = max_height + 10;

    for(int i = 0 ; i<n ; i++) {
        int x;
        std::cin >> x;
        v[1]++;
        v[x+1]--;
        min_h = std::min(min_h, x);
    }

    for(int i = 1 ; i<=max_height ; i++) {
        v[i] += v[i-1];
    }

    long long ans = 0;

    long long curr = 0;
    std::queue<long long> q;
    for(long long i = max_height ; i>min_h ; i--) {
        curr += v[i];
        q.push(v[i]);
        int extra = 0;
        while(curr >= k && q.size() > 0 && extra + q.front() <= k) {
            extra += q.front();
            q.pop();
        }
        if(extra > 0) {
            ans++;
        }
        curr -= extra;
    }

    if(curr > 0) ans++;

    std::cout << ans << "\n";

}