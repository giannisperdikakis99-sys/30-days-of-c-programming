#include <stdio.h>

int main(void) {
    int a = 10;
    int b = 20;
    int *p;

    p = &a;
    printf("p points at a, *p = %d\n", *p);

    p = &b;
    printf("p points at b, *p = %d\n", *p);

    return 0;
}
