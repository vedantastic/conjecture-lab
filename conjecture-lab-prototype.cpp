// Conjecture Lab - tiny prototype (C++, first-semester concepts only)
// Idea: test a famous "always prime" claim and hunt for the first counterexample.
#include <iostream>
using namespace std;

// Trial division: is n prime?
bool isPrime(long long n) {
    if (n < 2) return false;
    for (long long d = 2; d * d <= n; d++) {
        if (n % d == 0) return false;
    }
    return true;
}

// Smallest factor of n (n itself if n is prime)
long long smallestFactor(long long n) {
    for (long long d = 2; d * d <= n; d++) {
        if (n % d == 0) return d;
    }
    return n;
}

// The three built-in claims. Each one produces a number that the claim says is prime.
long long claim1(long long n) { return n * n + n + 41; }          // "n^2 + n + 41 is prime for every n"
long long claim2(long long n) { return (1LL << n) - 1; }          // "2^n - 1 is prime whenever n is prime"
long long claim3(long long n) { return (1LL << (1LL << n)) + 1; } // "2^(2^n) + 1 is always prime" (n <= 5 fits in long long)

int main() {
    cout << "=== Conjecture Lab (prototype) ===\n";
    cout << "1) n^2 + n + 41 is prime for every n\n";
    cout << "2) 2^n - 1 is prime whenever n is prime\n";
    cout << "3) 2^(2^n) + 1 is prime for every n (Fermat numbers)\n";
    cout << "Pick a claim (1-3): ";
    int choice;
    cin >> choice;

    long long limit;
    cout << "Search n from 0 up to: ";
    cin >> limit;

    // keep the numbers inside long long
    if (choice == 2 && limit > 62) limit = 62;
    if (choice == 3 && limit > 5) limit = 5;

    for (long long n = 0; n <= limit; n++) {
        if (choice == 2 && !isPrime(n)) continue; // claim 2 only talks about prime n

        long long value = 0;
        if (choice == 1) value = claim1(n);
        else if (choice == 2) value = claim2(n);
        else value = claim3(n);

        if (!isPrime(value)) {
            long long f = smallestFactor(value);
            cout << "\nCOUNTEREXAMPLE FOUND at n = " << n << "\n";
            cout << "value = " << value << " = " << f << " x " << value / f << "\n";
            cout << "So the claim is FALSE.\n";
            return 0;
        }
    }
    cout << "\nNo counterexample up to n = " << limit << ".\n";
    cout << "(That does NOT prove the claim - it only means we haven't broken it yet.)\n";
    return 0;
}
