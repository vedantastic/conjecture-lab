// "Unbroken" claims: famous open conjectures that nobody has broken yet.
// We check them up to a limit. Finding no counterexample is NOT a proof.
#include <iostream>
#include <vector>
using namespace std;

bool isPrime(long long n) {
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    if (n % 3 == 0) return n == 3;
    for (long long d = 5; d * d <= n; d += 6) {
        if (n % d == 0 || n % (d + 2) == 0) return false;
    }
    return true;
}

// Goldbach: every even number > 2 is the sum of two primes.
void goldbach(long long limit) {
    vector<bool> prime(limit + 1, true);          // sieve of Eratosthenes
    prime[0] = false;
    if (limit >= 1) prime[1] = false;
    for (long long i = 2; i * i <= limit; i++)
        if (prime[i])
            for (long long j = i * i; j <= limit; j += i) prime[j] = false;

    long long hardest = 4, hardestSmallest = 2;   // even number whose smallest prime partner is largest
    for (long long even = 4; even <= limit; even += 2) {
        long long p = 2;
        while (!(prime[p] && prime[even - p])) {
            p++;
            if (p > even / 2) {
                cout << "COUNTEREXAMPLE: " << even << " is not a sum of two primes!\n";
                return;
            }
        }
        if (p > hardestSmallest) { hardestSmallest = p; hardest = even; }
    }
    cout << "Every even number from 4 to " << limit << " is a sum of two primes.\n";
    cout << "Hardest case: " << hardest << " = " << hardestSmallest << " + " << hardest - hardestSmallest << "\n";
}

// Collatz: repeat "if even, halve; if odd, 3n+1". Claim: you always reach 1.
void collatz(long long limit) {
    long long bestStart = 1, bestSteps = 0;
    for (long long start = 1; start <= limit; start++) {
        long long n = start, steps = 0;
        while (n != 1) {
            n = (n % 2 == 0) ? n / 2 : 3 * n + 1;
            steps++;
            if (steps > 100000) {                 // safety stop
                cout << "Gave up on " << start << " after 100000 steps.\n";
                return;
            }
        }
        if (steps > bestSteps) { bestSteps = steps; bestStart = start; }
    }
    cout << "Every start from 1 to " << limit << " reaches 1.\n";
    cout << "Longest journey: " << bestStart << " takes " << bestSteps << " steps.\n";
}

// Legendre: there is always a prime between n^2 and (n+1)^2.
void legendre(long long limit) {
    for (long long n = 1; n <= limit; n++) {
        bool found = false;
        for (long long x = n * n + 1; x < (n + 1) * (n + 1); x++) {
            if (isPrime(x)) { found = true; break; }
        }
        if (!found) {
            cout << "COUNTEREXAMPLE: no prime between " << n * n << " and " << (n + 1) * (n + 1) << "!\n";
            return;
        }
    }
    cout << "Every n from 1 to " << limit << " has a prime between n^2 and (n+1)^2.\n";
}

int main() {
    cout << "=== Unbroken claims ===\n";
    cout << "1) Goldbach: every even number > 2 is a sum of two primes\n";
    cout << "2) Collatz: the 3n+1 process always reaches 1\n";
    cout << "3) Legendre: there is always a prime between n^2 and (n+1)^2\n";
    cout << "Pick a claim (1-3): ";
    int choice;
    cin >> choice;
    cout << "Check up to: ";
    long long limit;
    cin >> limit;

    if (choice == 1) goldbach(limit);
    else if (choice == 2) collatz(limit);
    else legendre(limit);

    cout << "(No counterexample found does NOT prove the claim. Unbroken is not the same as true.)\n";
    return 0;
}
