#include <iostream>

using namespace std;

// Binary exponentiation in O(log exp) time.
double powerFast(double base, unsigned long long exp) {
    if (exp == 0) {
        return 1.0;
    }
    double half = powerFast(base, exp / 2);
    return (exp % 2 == 0) ? half * half : base * half * half;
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

    // Safely compute |exp| without signed overflow for LLONG_MIN.
    unsigned long long absExp = exp < 0
        ? static_cast<unsigned long long>(-(exp + 1)) + 1ULL
        : static_cast<unsigned long long>(exp);

    double result = powerFast(base, absExp);
    if (exp < 0) {
        result = 1.0 / result;
    }

    cout << base << "^" << exp << " = " << result << "\n";
    return 0;
}
