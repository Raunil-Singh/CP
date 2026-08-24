#include <iostream>
#include <iomanip>
 
double pow(double num, int expo) {
    if(expo == 0) return 1.0;
    else if(expo&1) return num * pow(num*num, expo/2);
    else return pow(num*num, expo/2);
}
 
int main() {
    int n, k;
    std::cin >> n >> k;
 
    double ans = k;
    for(int i = 1 ; i<k ; i++) {
        ans -= pow(static_cast<double>(i)/static_cast<double>(k), n);
    }
 
    std::cout << std::fixed << std::setprecision(6) << ans << "\n";
 
}