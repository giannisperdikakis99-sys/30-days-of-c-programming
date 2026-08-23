/*
 * Day 10 - Exercise 1
 *
 * Write a recursive function `int gcdRecursive(int a, int b)` that computes
 * the greatest common divisor of two positive integers using:
 *   gcd(a, 0) = a               (base case)
 *   gcd(a, b) = gcd(b, a % b)   (recursive case, b != 0)
 *
 * Read two positive integers from the user and print their GCD.
 */
#include <stdio.h>

int gcdRecursive(int a, int b);

int main(void) {
    int a = 0, b = 0;

    printf("Enter two positive integers: ");
    scanf("%d %d", &a, &b);

    // TODO: call gcdRecursive(a, b) and print the result

    return 0;
}

int gcdRecursive(int a, int b) {
    // TODO: implement using the base case and recursive case described above
    return 0;
}
