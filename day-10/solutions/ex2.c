#include <stdio.h>

int sumDigits(int n);

int main(void) {
    int n = 0;

    printf("Enter a non-negative integer: ");
    scanf("%d", &n);

    printf("Sum of digits = %d\n", sumDigits(n));

    return 0;
}

int sumDigits(int n) {
    if (n < 10) {
        return n;
    }
    return (n % 10) + sumDigits(n / 10);
}
