/*
 * Day 28 - Exercise 2: Popcount and power-of-two check
 *
 * 1. Implement `int count_set_bits(unsigned int n)` returning how many
 *    bits of n are 1.
 * 2. Implement `bool is_power_of_two(unsigned int n)` returning true
 *    if n is a power of two (and n != 0), false otherwise.
 * 3. In main(), test both against several values (0, 1, 2, 3, 16, 100,
 *    1024) and print the results.
 */

#include <stdio.h>
#include <stdbool.h>

int count_set_bits(unsigned int n) {
    // TODO
    return 0;
}

bool is_power_of_two(unsigned int n) {
    // TODO
    return false;
}

int main(void) {
    unsigned int tests[] = {0, 1, 2, 3, 16, 100, 1024};
    int count = (int)(sizeof(tests) / sizeof(tests[0]));

    for (int i = 0; i < count; i++) {
        unsigned int n = tests[i];
        printf("n=%u set_bits=%d power_of_two=%s\n",
               n, count_set_bits(n), is_power_of_two(n) ? "yes" : "no");
    }

    return 0;
}
