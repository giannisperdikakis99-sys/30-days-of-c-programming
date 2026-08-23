#include <stdio.h>

int main(void) {
    int n = 0;

    printf("Enter N: ");
    scanf("%d", &n);

    int i = 1;
    while (i <= n) {
        printf("%d\n", i);
        i++;
    }

    printf("Even numbers:\n");
    int j = 1;
    while (j <= n) {
        if (j % 2 == 0) {
            printf("%d\n", j);
        }
        j++;
    }

    return 0;
}
