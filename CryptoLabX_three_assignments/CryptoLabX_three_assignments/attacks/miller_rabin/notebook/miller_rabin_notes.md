# Miller–Rabin Notebook Notes

## Main idea
Miller–Rabin is a probabilistic primality test. It can quickly identify
composite numbers and, after enough independent rounds, gives a very
strong confidence that a candidate is prime.

For an odd candidate n, write:
n - 1 = d * 2^s, where d is odd.

For each chosen base a, calculate x = a^d mod n.
If x is 1 or n-1, the round passes. Otherwise repeatedly square x
modulo n. If n-1 is never reached, n is composite.

## Why generate an odd 512-bit candidate?
The top bit is set to guarantee exactly 512 bits. The lowest bit is set
to 1 to make the candidate odd. Even numbers greater than 2 cannot be prime.

## Verification
The program runs 40 Miller–Rabin rounds and then tries an independent
check using OpenSSL. If OpenSSL is unavailable, it tries SymPy.

## Report
The program records the candidate, actual bit length, candidates tested,
number of rounds, and execution time in a text file and CSV file.
