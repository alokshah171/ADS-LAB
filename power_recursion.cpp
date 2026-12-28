#include <iostream>

using namespace std;

// Binary exponentiation in O(log |exp|) time.
double powerFast(double base, long long exp) {
    if (exp == 0) {
        return 1.0;
    }
    if (exp < 0) {
        return 1.0 / powerFast(base, -exp);
    }
    double half = powerFast(base, exp / 2);
    if (exp % 2 == 0) {
        return half * half;
    }
    return base * half * half;
}

int main() {
    double base;
    long long exp;

    cout << "Enter base: ";
    if (!(cin >> base)) {
        cout << "Invalid base.\n";
        return 1;
    }

    cout << "Enter integer exponent: ";
    if (!(cin >> exp)) {
        cout << "Invalid exponent.\n";
        return 1;
    }

    if (base == 0.0 && exp < 0) {
        cout << "Undefined: cannot raise 0 to a negative exponent.\n";
        return 1;
    }

    cout << base << "^" << exp << " = " << powerFast(base, exp) << "\n";
    return 0;
}
