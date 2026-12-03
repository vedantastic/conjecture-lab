# Conjecture Lab

A small C++ tool that tries to break famous maths claims. Pick a claim such as
"n² + n + 41 is prime for every n" and it searches for the first counterexample.

Work in progress, started December 2026 as a project for SDSLabs Winter of Code.

## What it does

- **Busted claims:** checks claims that turn out to be false and shows the first
  counterexample with its factors.
- **Unbroken claims:** checks famous open conjectures (Goldbach, Collatz, Legendre)
  up to a limit. Finding no counterexample does not prove them.
- **Ulam spiral:** draws the primes in a spiral as an SVG picture.

## Files

| File | What it does |
| --- | --- |
| `conjecture-lab-prototype.cpp` | Tests three claims that turn out to be false |
| `unbroken-claims.cpp` | Checks Goldbach, Collatz and Legendre up to a limit |
| `ulam-spiral.cpp` | Writes `ulam.svg`, a spiral of the primes |
| `prime-speed-test.cpp` | Compares three ways of testing for primes |

## How to run

You only need a C++ compiler (g++ or Visual Studio).

```
g++ -std=c++17 conjecture-lab-prototype.cpp -o conjecture
./conjecture
```

On Windows, run `conjecture.exe` instead of `./conjecture`.

Example (claim 1, search up to 100):

```
COUNTEREXAMPLE FOUND at n = 40
value = 1681 = 41 x 41
So the claim is FALSE.
```

## Ulam spiral

```
g++ -std=c++17 ulam-spiral.cpp -o ulam
./ulam
```

Open `ulam.svg` in a web browser.

![Ulam spiral](ulam-preview.png)

## Roadmap

- [x] Prototype with three built-in false claims
- [x] First versions of the Ulam spiral and the open-conjecture checks
- [ ] Command-line flags and simple tests
- [ ] User-typed formulas (needs an expression parser)
- [ ] Miller-Rabin primality test and big-number handling
- [ ] Timing table comparing the speed-ups

## About

Made by Vedant Garg, a first-year Electrical Engineering student at IIT Roorkee.
