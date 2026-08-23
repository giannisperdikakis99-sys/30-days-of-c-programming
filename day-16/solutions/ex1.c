#include <stdio.h>

void increment(int *n) {
    *n = *n + 1;
}

int main(void) {
    int count = 5;

    printf("before: %d\n", count);
    increment(&count);
    printf("after:  %d\n", count);

    return 0;
}
