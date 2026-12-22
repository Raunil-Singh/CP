#include <bits/stdc++.h>
#include <utility>
using namespace std;

#define inp(x) for(auto &loop_variable_temporary : x) cin >> loop_variable_temporary;
#define int long long // upto 9.2 * (10^18)
#define vi vector<int>
#define vpii vector<pair<int, int>>
#define vvpii vector<vector<pair<int, int>>>
#define pii pair<int, int>
#define vvi vector<vector<int>>
#define all(x) x.begin(), x.end()

mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

const long double eps = 1e-12;
constexpr int MOD = 998244353;
constexpr int inf = 1LL<<60;

void preprocessing() {
}

void solve(int tc_no) {
    int n;
    cin >> n;
    map<int, vi> mpp;
    vvi data(1);
    for(int i = 1 ; i<=n ; i++) {
        int s, e, t;
        cin >> s >> e >> t;
        data.push_back({s, e, t});
        mpp[s].push_back(i);
        mpp[e].push_back(-i);
    }
    map<int, set<int>> swords; // t -> {i}
    int ans = 0;
    int last = mpp.begin()->first;
    for(auto itr = mpp.begin() ; itr != mpp.end() ; itr++) {
        auto & [lvl, actions] = *itr;
        cout << lvl << " ==> " ;
        bool flag = true;
        sort(all(actions)); // need to fix
        auto [best, st] = (swords.size() ? make_pair(swords.begin()->first, *swords.begin()->second.begin()) : 
                                            make_pair(inf, inf));

        int cnt = (lvl - max(last, st)) / best;
        ans += cnt;
        if(last > st) last += cnt * best;
        else last = st + cnt*best;
        int prev_best = inf;
        cout << ans << "\n";
        for(int num : actions) {
            if(num < 0) {
                swords[data[-num][2]].erase(-num);
                if(swords[data[-num][2]].size() == 0) swords.erase(data[-num][2]);
            } else {
                while(flag && !swords.empty() && prev_best == inf) {
                    auto& time = swords.begin()->first;
                    auto & options = swords.begin()->second;
                    while(!options.empty()) {
                        int option = *options.begin();
                        if(last + time > data[option][1]) {
                            options.erase(option);
                        } else break;
                    }
                    if(options.empty()) swords.erase(time);
                    else prev_best = time;
                }
                flag = false;
                swords[data[num][2]].insert(num);
            }
        }
        // if(best != inf || prev_best != inf) {
        //     ans += 1;
        //     last = min(last + prev_best, lvl + best);
        // }
        // cout << last << " " << ans << "\n";
    }
    cout << ans << "\n";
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