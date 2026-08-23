#include <stdio.h>

int main(void) {
    int value = 42;
    int *ptr = &value;

    printf("value:  %d\n", value);
    printf("&value: %p\n", (void *)&value);
    printf("ptr:    %p\n", (void *)ptr);
    printf("*ptr:   %d\n", *ptr);

    *ptr = 100;

    printf("value after *ptr = 100: %d\n", value);

    return 0;
}
