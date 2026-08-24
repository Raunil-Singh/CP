#include <iostream>
#include <vector>

int main() {
    int n, x;
    std::cin >> n >> x;
    std::vector<int> w(n);
    for(int &t : w) std::cin >> t;

    int tot_masks = 1<<n;

    std::vector<int> trips(tot_masks, n*3);
    std::vector<int> room(tot_masks, 0);

    trips[0] = 0;
    room[0] = 0;

    for(int mask = 1 ; mask < tot_masks ; mask++) {
        for(int bit = 0 ; bit < n ; bit++) {
            if(mask & (1<<bit)) {
                int nm = mask ^ (1<<bit);
                int tr = trips[nm], r = room[nm];
                if(r >= w[bit]) {
                    r -= w[bit];
                } else {
                    tr++;
                    r = x - w[bit];
                }
                if(tr < trips[mask] || (tr == trips[mask] && r > room[mask])) {
                    trips[mask] = tr;
                    room[mask] = r;
                }
            }
        }
    }

    std::cout << trips[tot_masks-1] << "\n";

}