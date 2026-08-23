/*
 * Day 25 - Exercise 1: Digit sum, recursively and iteratively
 *
 * 1. Write a recursive function `int sum_digits(int n)` that returns the
 *    sum of the decimal digits of a non-negative integer n.
 *    e.g. sum_digits(1729) -> 1+7+2+9 -> 19
 *    Base case: n < 10 -> return n.
 *    Recursive case: (n % 10) + sum_digits(n / 10).
 *
 * 2. Write an iterative version `int sum_digits_iter(int n)` that computes
 *    the same result with a loop instead of recursion.
 *
 * 3. In main(), test both functions against several inputs and print
 *    whether they agree.
 */

#include <stdio.h>

int sum_digits(int n) {
    // TODO: implement recursively
    return 0;
}

int sum_digits_iter(int n) {
    // TODO: implement iteratively
    return 0;
}

int main(void) {
    int tests[] = {0, 7, 42, 1729, 999999};
    int count = (int)(sizeof(tests) / sizeof(tests[0]));

    for (int i = 0; i < count; i++) {
        int n = tests[i];
        int rec = sum_digits(n);
        int it = sum_digits_iter(n);
        printf("n=%d recursive=%d iterative=%d %s\n",
               n, rec, it, (rec == it) ? "OK" : "MISMATCH");
    }

    return 0;
}
