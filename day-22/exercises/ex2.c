/*
 * Exercise 2: Conditional compilation
 *
 * 1. Define a function-like macro IS_EVEN(n) that expands to an
 *    expression that is true when n is even.
 * 2. Use #ifdef VERBOSE / #else / #endif so that:
 *      - if VERBOSE is defined, the program prints a detailed message
 *        for numbers 1..10 saying whether each is even or odd
 *      - otherwise, it just prints the even numbers from 1..10
 *
 * Compile once as `gcc ex2.c -o ex2` and once as
 * `gcc -DVERBOSE ex2.c -o ex2_verbose` to see both branches.
 */

#include <stdio.h>

/* TODO: #define IS_EVEN(n) ... */

int main(void) {
    for (int i = 1; i <= 10; i++) {
#ifdef VERBOSE
        /* TODO: print a detailed even/odd message for i */
#else
        /* TODO: print i only if it's even */
#endif
    }

    return 0;
}
