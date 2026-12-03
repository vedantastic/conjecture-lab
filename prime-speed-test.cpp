#include <iostream>
#include <chrono>
using namespace std;

// Version 1: check every number up to sqrt(n)
bool isPrime1(long long n) {
    if (n < 2) return false;
    for (long long d = 2; d * d <= n; d++)
        if (n % d == 0) return false;
    return true;
}

// Version 2: test 2 once, then only odd divisors
bool isPrime2(long long n) {
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    for (long long d = 3; d * d <= n; d += 2)
        if (n % d == 0) return false;
    return true;
}

// Version 3: test 2 and 3, then only numbers of the form 6k-1 and 6k+1
bool isPrime3(long long n) {
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    if (n % 3 == 0) return n == 3;
    for (long long d = 5; d * d <= n; d += 6)
        if (n % d == 0 || n % (d + 2) == 0) return false;
    return true;
}

int main() {
    // correctness: all three must agree
    for (long long n = 0; n <= 2000000; n++) {
        bool a = isPrime1(n);
        if (a != isPrime2(n) || a != isPrime3(n)) { cout << "MISMATCH at " << n << "\n"; return 1; }
    }
    cout << "All three versions agree for n = 0..2,000,000\n";

    // speed: count primes in a range of large numbers
    long long lo = 1000000000000LL, hi = lo + 300000;
    auto timeIt = [&](bool (*f)(long long), const char* name) {
        auto t0 = chrono::steady_clock::now();
        int count = 0;
        for (long long n = lo; n < hi; n++) if (f(n)) count++;
        auto t1 = chrono::steady_clock::now();
        cout << name << ": " << count << " primes, "
             << chrono::duration<double>(t1 - t0).count() << " s\n";
    };
    timeIt(isPrime1, "every divisor   ");
    timeIt(isPrime2, "odd divisors    ");
    timeIt(isPrime3, "6k-1 / 6k+1     ");
}
