#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> arr(n+1);
    arr[0] = 1;
    for(int i = 1 ; i<=n ; i++) {
        for(int roll = 1 ; roll <= 6 ; roll++) {
            if(i - roll < 0) continue;
            arr[i] = (arr[i] + arr[i-roll]) % (1'000'000'007);
        }
    }
    cout << arr.back() << "\n";
}