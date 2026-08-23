#include <stdio.h>

union Data {
    int i;
    double d;
    char c;
};

int main(void) {
    union Data data;

    printf("sizeof(union Data) = %zu\n", sizeof(union Data));

    data.i = 42;
    printf("i = %d\n", data.i);

    data.d = 3.14159;
    printf("d = %f\n", data.d);

    /* the bytes that used to hold `i` were overwritten by `d` */
    printf("i (stale, after writing d) = %d\n", data.i);

    data.c = 'A';
    printf("c = %c\n", data.c);

    return 0;
}
