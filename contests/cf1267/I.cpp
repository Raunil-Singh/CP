#include <bits/stdc++.h>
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

struct compare {
    bool operator()(int a, int b){ 
        cout << "? " << a << " " << b << endl;
        char c; cin >> c;
        return c == '>';
    }
};

void solve(int tc_no) {
    int n; cin >> n;
    vector<int> nums(2*n);
    for(int i = 0 ; i<2*n ; i++) nums[i] = i+1;

    shuffle(all(nums), RNG);
    shuffle(all(nums), RNG);

    priority_queue<int, vi, compare> pq1; //(nums.begin(), nums.begin()+n);
    priority_queue<int, vi, compare> pq2; //(nums.begin()+n, nums.end());
    
    for(int i = 0 ; i<n ; i++) pq1.push(nums[i]);
    for(int i = n ; i<2*n ; i++) pq2.push(nums[i]);

    compare comp;

    int p1 = n-1, p2 = n*2-1;
    while(n--) {
        if(comp(pq1.top(), pq2.top())) pq2.pop();
        else pq1.pop();
    }
    // for(int x : nums) cout << x << " "; cout << "\n";
    // cout << p1 << " " << p2 << "\n";
    cout << "!" << endl;
}

int32_t main() {
    // ios::sync_with_stdio(false);
    // cin.tie(nullptr);

    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    // cout << fixed;
    cout << setprecision(10);

    preprocessing();

    int t{1};
    cin >> t; // Update me!
    for(int i{1} ; i<=t ; i++)
        solve(i);

    return 0;
}