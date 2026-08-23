#include <stdio.h>

int gcdRecursive(int a, int b);

int main(void) {
    int a = 0, b = 0;

    printf("Enter two positive integers: ");
    scanf("%d %d", &a, &b);

    printf("gcd(%d, %d) = %d\n", a, b, gcdRecursive(a, b));

    return 0;
}

int gcdRecursive(int a, int b) {
    if (b == 0) {
        return a;
    }
    return gcdRecursive(b, a % b);
}
