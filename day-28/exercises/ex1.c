/*
 * Day 28 - Exercise 1: Bit manipulation helpers
 *
 * 1. Implement `unsigned int set_bit(unsigned int value, int n)` --
 *    return value with bit n set to 1.
 * 2. Implement `unsigned int clear_bit(unsigned int value, int n)` --
 *    return value with bit n set to 0.
 * 3. Implement `unsigned int toggle_bit(unsigned int value, int n)` --
 *    return value with bit n flipped.
 * 4. Implement `int check_bit(unsigned int value, int n)` -- return 1
 *    if bit n is set, 0 otherwise.
 * 5. Implement `void print_binary(unsigned int value, int bits)` to
 *    print the lowest `bits` bits of value, most significant bit first.
 * 6. In main(), start from a value, print it in binary, then apply
 *    each operation in turn and print the result after each step.
 */

#include <stdio.h>

unsigned int set_bit(unsigned int value, int n) {
    // TODO
    return value;
}

unsigned int clear_bit(unsigned int value, int n) {
    // TODO
    return value;
}

unsigned int toggle_bit(unsigned int value, int n) {
    // TODO
    return value;
}

int check_bit(unsigned int value, int n) {
    // TODO
    return 0;
}

void print_binary(unsigned int value, int bits) {
    // TODO: print the lowest `bits` bits of value, MSB first
}

int main(void) {
    unsigned int value = 0x0A; // 0b00001010

    printf("start:   ");
    print_binary(value, 8);

    value = set_bit(value, 0);
    printf("set 0:   ");
    print_binary(value, 8);

    value = clear_bit(value, 1);
    printf("clear 1: ");
    print_binary(value, 8);

    value = toggle_bit(value, 3);
    printf("toggle 3:");
    print_binary(value, 8);

    printf("bit 3 is %s\n", check_bit(value, 3) ? "set" : "clear");

    return 0;
}
