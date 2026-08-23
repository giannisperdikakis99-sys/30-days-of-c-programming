/*
 * Day 16 - Exercise 2
 *
 * Write a function `void swap(int *a, int *b)` that swaps the values
 * pointed to by `a` and `b`. Call it from main() on two variables and
 * print their values before and after to confirm the swap worked.
 */

#include <stdio.h>

void swap(int *a, int *b) {
    // TODO: swap *a and *b using a temporary variable
}

int main(void) {
    int x = 1;
    int y = 2;

    printf("before: x=%d y=%d\n", x, y);
    // TODO: call swap, passing the addresses of x and y
    printf("after:  x=%d y=%d\n", x, y);

    return 0;
}
