#include <stdio.h>
#include <stdbool.h>

int count_set_bits(unsigned int n) {
    int count = 0;
    while (n) {
        count += (int)(n & 1u);
        n >>= 1;
    }
    return count;
}

bool is_power_of_two(unsigned int n) {
    return n != 0 && (n & (n - 1)) == 0;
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
