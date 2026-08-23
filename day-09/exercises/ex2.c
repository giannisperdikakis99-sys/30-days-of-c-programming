/*
 * Day 09 - Exercise 2
 *
 * Write a function `void printSeparator(char symbol, int length)` that
 * prints a line made of `length` copies of `symbol` followed by a newline.
 * Use it in main to print a small report:
 *   ===== (separator)
 *   Report Title
 *   ===== (separator)
 *   ... body ...
 *   ----- (separator, different symbol)
 */
#include <stdio.h>

void printSeparator(char symbol, int length);

int main(void) {
    // TODO: call printSeparator to print a line of '=' characters
    printf("Report Title\n");
    // TODO: call printSeparator again
    printf("Everything looks good.\n");
    // TODO: call printSeparator with a different symbol, e.g. '-'

    return 0;
}

void printSeparator(char symbol, int length) {
    // TODO: print `symbol` `length` times, then a newline
}
