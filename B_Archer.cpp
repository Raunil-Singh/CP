#include <iomanip>
#include <iostream>

int main() {
    int a, b, c, d;
    std::cin >> a >> b >> c >> d;

    double p1 = static_cast<double>(a)/b, p2 = static_cast<double>(c)/d;

    std::cout << std::setprecision(10) << p1 * (1 / (1 - (1-p1) * (1-p2))) << "\n";
}