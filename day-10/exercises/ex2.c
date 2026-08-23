/*
 * Day 10 - Exercise 2
 *
 * Write a recursive function `int sumDigits(int n)` that sums the digits
 * of a non-negative integer n.
 *   Base case: n < 10           -> return n
 *   Recursive case: n >= 10     -> return (n % 10) + sumDigits(n / 10)
 *
 * Example: sumDigits(1234) = 1 + 2 + 3 + 4 = 10
 */
#include <stdio.h>

int sumDigits(int n);

int main(void) {
    int n = 0;

    printf("Enter a non-negative integer: ");
    scanf("%d", &n);

    // TODO: call sumDigits(n) and print the result

    return 0;
}

int sumDigits(int n) {
    // TODO: implement using the base case and recursive case described above
    return 0;
}
