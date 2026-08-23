#include <stdio.h>

int main(void) {
    int n = 0;

    printf("Enter N: ");
    scanf("%d", &n);

    for (int i = 1; i <= 10; i++) {
        printf("%d x %d = %d\n", n, i, n * i);
    }

    printf("\nBonus: full 10x10 grid\n");
    for (int row = 1; row <= 10; row++) {
        for (int col = 1; col <= 10; col++) {
            printf("%4d", row * col);
        }
        printf("\n");
    }

    return 0;
}
