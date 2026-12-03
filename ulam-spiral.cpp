// Ulam spiral -> SVG file (C++17, standard library only)
// Write the numbers 1, 2, 3, ... in a square spiral and mark the primes.
// Primes tend to line up along diagonals, which makes hidden patterns visible.
#include <fstream>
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

int main() {
    int size;
    cout << "Spiral size (odd number, e.g. 201): ";
    cin >> size;
    if (size < 3) size = 3;
    if (size % 2 == 0) size++;

    // grid[row][col] holds the number written in that cell
    vector<vector<long long>> grid(size, vector<long long>(size, 0));

    // Walk the spiral outward from the centre: right, up, left, down, with growing step lengths.
    int row = size / 2, col = size / 2;
    long long value = 1;
    grid[row][col] = value++;
    int dr[4] = {0, -1, 0, 1};
    int dc[4] = {1, 0, -1, 0};
    int dir = 0, steps = 1;
    while (value <= (long long)size * size) {
        for (int turn = 0; turn < 2 && value <= (long long)size * size; turn++) {
            for (int s = 0; s < steps && value <= (long long)size * size; s++) {
                row += dr[dir];
                col += dc[dir];
                grid[row][col] = value++;
            }
            dir = (dir + 1) % 4;
        }
        steps++;
    }

    // Write the SVG: one small square per prime.
    int cell = 4;
    int pixels = size * cell;
    ofstream out("ulam.svg");
    out << "<svg xmlns='http://www.w3.org/2000/svg' width='" << pixels << "' height='" << pixels
        << "' viewBox='0 0 " << pixels << " " << pixels << "'>\n";
    out << "<rect width='100%' height='100%' fill='#0b1020'/>\n";
    int primeCount = 0;
    for (int r = 0; r < size; r++) {
        for (int c = 0; c < size; c++) {
            long long v = grid[r][c];
            if (!isPrime(v)) continue;
            primeCount++;
            out << "<rect x='" << c * cell << "' y='" << r * cell << "' width='" << cell - 1
                << "' height='" << cell - 1 << "' fill='#8fb4ff'/>\n";
        }
    }
    out << "</svg>\n";
    out.close();

    cout << "Wrote ulam.svg (" << size << " x " << size << " cells, " << primeCount << " primes).\n";
    cout << "Open ulam.svg in a web browser to see it.\n";
    return 0;
}
