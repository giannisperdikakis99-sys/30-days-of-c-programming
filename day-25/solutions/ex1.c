#include <stdio.h>

int sum_digits(int n) {
    if (n < 10) {
        return n;
    }
    return (n % 10) + sum_digits(n / 10);
}

int sum_digits_iter(int n) {
    int total = 0;
    while (n > 0) {
        total += n % 10;
        n /= 10;
    }
    return total;
}

int main(void) {
    int tests[] = {0, 7, 42, 1729, 999999};
    int count = (int)(sizeof(tests) / sizeof(tests[0]));

    for (int i = 0; i < count; i++) {
        int n = tests[i];
        int rec = sum_digits(n);
        int it = sum_digits_iter(n);
        printf("n=%d recursive=%d iterative=%d %s\n",
               n, rec, it, (rec == it) ? "OK" : "MISMATCH");
    }

    return 0;
}
