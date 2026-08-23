/*
 * Day 16 - Exercise 1
 *
 * Write a function `void increment(int *n)` that adds 1 to whatever
 * `n` points to. Call it from main() on a local variable, printing
 * the variable's value before and after the call.
 */

#include <stdio.h>

void increment(int *n) {
    // TODO: dereference n and add 1 to it
}

int main(void) {
    int count = 5;

    printf("before: %d\n", count);
    // TODO: call increment, passing the address of count
    printf("after:  %d\n", count);

    return 0;
}
