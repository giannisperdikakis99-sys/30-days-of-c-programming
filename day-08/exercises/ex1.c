/*
 * Day 08 - Exercise 1
 *
 * Read an integer N from the user and use a `for` loop to compute the
 * sum of all integers from 1 to N (inclusive). Print the result.
 *
 * Example: N = 5 -> sum = 1+2+3+4+5 = 15
 */
#include <stdio.h>

int main(void) {
    int n = 0;
    int sum = 0;

    printf("Enter N: ");
    scanf("%d", &n);

    // TODO: use a for loop to accumulate 1..n into sum

    printf("Sum = %d\n", sum);
    return 0;
}
