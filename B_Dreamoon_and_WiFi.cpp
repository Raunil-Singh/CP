#include <iomanip>
#include <iostream>

int main() {
    std::string s1, s2;
    std::cin >> s1 >> s2;

    int tar = 0, curr = 0, k = 0;
    for(char c : s1) if(c == '+') tar++; else if(c == '-') tar--;
    for(char c : s2) if(c == '+') curr++; else if(c == '-') curr--; else k++;

    int d = std::abs(tar - curr);

    if(k < d || (k-d) % 2 == 1) {
        std::cout << 0 << "\n";
        return 0;
    }

    double ans = 1.0;

    for(int i = 1 ; i <= (k+d)/2 ; i++) {
        ans *= static_cast<double>(k - i + 1)/i;
    }

    for(int i = 0 ; i<k ; i++) ans /= 2.0;

    std::cout << std::setprecision(20) << ans << "\n";

}