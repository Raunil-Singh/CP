#include <iomanip>
#include <iostream>
using std::cout;

int main() {
    double answer = 0;
    double denom = 1;

    for(int i = 1 ; i<100 ; i++) {
        denom *= 2;
        
        double curr = (100.0-i) * (1 - 1.0/denom);
        answer = std::max(answer, curr);
    
        cout << i << "\t-> " << std::setprecision(10) << curr << "\n"; 
    }

    cout << answer << "\n";
}