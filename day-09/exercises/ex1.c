/*
 * Day 09 - Exercise 1
 *
 * Write a function `int isEven(int n)` that returns 1 if n is even,
 * 0 otherwise. In main, ask the user how many numbers they want to check,
 * then read each one and print whether it's even or odd using isEven.
 */
#include <stdio.h>

int isEven(int n);

int main(void) {
    int count = 0;

    printf("How many numbers to check? ");
    scanf("%d", &count);

    for (int i = 0; i < count; i++) {
        int value = 0;
        printf("Enter a number: ");
        scanf("%d", &value);

        // TODO: call isEven(value) and print "even" or "odd"
    }

    return 0;
}

int isEven(int n) {
    // TODO: return 1 if n is even, 0 otherwise
    return 0;
}
