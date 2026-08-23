/*
 * Exercise 1: Unions
 *
 * Define a union named `Data` that can hold either:
 *   - an int   (member `i`)
 *   - a double (member `d`)
 *   - a char   (member `c`)
 *
 * In main:
 *   1. Print sizeof(union Data).
 *   2. Assign a value to `i` and print it.
 *   3. Assign a value to `d` and print it.
 *   4. Immediately re-read `i` and print it, to show it no longer
 *      holds the value you set in step 2 (the bytes were overwritten).
 *   5. Assign a value to `c` and print it.
 */

#include <stdio.h>

/* TODO: define union Data with members i (int), d (double), c (char) */

int main(void) {
    /* TODO: declare a union Data variable */

    /* TODO: print sizeof the union */

    /* TODO: set and print the int member */

    /* TODO: set and print the double member */

    /* TODO: re-read and print the int member to show it's now stale */

    /* TODO: set and print the char member */

    return 0;
}
