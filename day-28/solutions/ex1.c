#include <stdio.h>

unsigned int set_bit(unsigned int value, int n) {
    return value | (1u << n);
}

unsigned int clear_bit(unsigned int value, int n) {
    return value & ~(1u << n);
}

unsigned int toggle_bit(unsigned int value, int n) {
    return value ^ (1u << n);
}

int check_bit(unsigned int value, int n) {
    return (int)((value >> n) & 1u);
}

void print_binary(unsigned int value, int bits) {
    for (int i = bits - 1; i >= 0; i--) {
        putchar((value & (1u << i)) ? '1' : '0');
    }
    putchar('\n');
}

int main(void) {
    unsigned int value = 0x0A; // 0b00001010

    printf("start:    ");
    print_binary(value, 8);

    value = set_bit(value, 0);
    printf("set 0:    ");
    print_binary(value, 8);

    value = clear_bit(value, 1);
    printf("clear 1:  ");
    print_binary(value, 8);

    value = toggle_bit(value, 3);
    printf("toggle 3: ");
    print_binary(value, 8);

    printf("bit 3 is %s\n", check_bit(value, 3) ? "set" : "clear");

    return 0;
}
