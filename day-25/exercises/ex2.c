/*
 * Day 25 - Exercise 2: Memoized Fibonacci vs. naive tree recursion
 *
 * 1. Implement `long fib_naive(int n)` using plain tree recursion
 *    (fib(n) = fib(n-1) + fib(n-2)), incrementing `naive_calls` once at
 *    the top of every call.
 *
 * 2. Implement `long fib_memo(int n)` using the `memo`/`computed` arrays
 *    below to cache results, incrementing `memo_calls` once at the top
 *    of every call.
 *
 * 3. In main(), call both for a moderate n (e.g. 25) and print how many
 *    calls each version made, to see memoization's effect.
 */

#include <stdio.h>

#define MAX_N 50

long memo[MAX_N];
int computed[MAX_N]; // 0 = not cached yet, 1 = cached

long naive_calls = 0;
long memo_calls = 0;

long fib_naive(int n) {
    naive_calls++;
    // TODO: implement naive tree-recursive fibonacci
    return 0;
}

long fib_memo(int n) {
    memo_calls++;
    // TODO: implement memoized fibonacci using memo[] and computed[]
    return 0;
}

int main(void) {
    int n = 25;

    long naive_result = fib_naive(n);
    long memo_result = fib_memo(n);

    printf("fib_naive(%d) = %ld, calls = %ld\n", n, naive_result, naive_calls);
    printf("fib_memo(%d)  = %ld, calls = %ld\n", n, memo_result, memo_calls);

    return 0;
}
