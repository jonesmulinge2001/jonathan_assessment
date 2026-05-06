#include <stdio.h>
#include <math.h>

long pthFactor(long n, long p) {
    // store factors in two halves:
    // small[]  -> factors from 1 up to sqrt(n)
    // large[]  -> corresponding n/i values
    long small[100000];  // quick assumption: factor count won't explode
    long large[100000];

    int sc = 0, lc = 0; // counters for both arrays

    // loop only up to sqrt(n) to avoid unnecessary work
    for (long i = 1; i * i <= n; i++) {

        // if i divides n, it's a factor
        if (n % i == 0) {
            small[sc++] = i;

            // avoid duplicate when n is a perfect square (e.g., 36 -> 6*6)
            if (i != n / i) {
                large[lc++] = n / i;
            }
        }
    }

    // total number of factors found
    long total = sc + lc;

    // if p is out of range, nothing to return
    if (p > total) return 0;

    // first part (small[]) is already sorted ascending
    if (p <= sc) {
        return small[p - 1];
    }

    // second part (large[]) is in descending order,
    // so we index it backwards to simulate ascending order
    return large[lc - (p - sc)];
}