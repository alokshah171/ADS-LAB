#include <iostream>
#include <vector>

using namespace std;

long long fibMemo(int n, vector<long long>& memo) {
    if (n <= 1) {
        return n;
    }
    if (memo[n] != -1) {
        return memo[n];
    }
    memo[n] = fibMemo(n - 1, memo) + fibMemo(n - 2, memo);
    return memo[n];
}

void printIterative(int terms) {
    cout << "Iterative: ";
    long long a = 0, b = 1;
    for (int i = 0; i < terms; ++i) {
        cout << a << " ";
        long long next = a + b;
        a = b;
        b = next;
    }
    cout << "\n";
}

void printRecursive(int terms) {
    vector<long long> memo(terms, -1);
    cout << "Recursive (memoized): ";
    for (int i = 0; i < terms; ++i) {
        cout << fibMemo(i, memo) << " ";
    }
    cout << "\n";
}

int main() {
    int terms;
    cout << "Enter number of Fibonacci terms: ";
    if (!(cin >> terms) || terms <= 0) {
        cout << "Please enter a positive integer.\n";
        return 1;
    }

    if (terms > 93) {
        cout << "Warning: values past 93 terms overflow 64-bit signed integers.\n";
    }

    printIterative(terms);
    printRecursive(terms);

    return 0;
}
