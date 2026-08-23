#include <stdio.h>

int main(void) {
    int height = 0;

    printf("Enter height: ");
    scanf("%d", &height);

    for (int row = 1; row <= height; row++) {
        for (int col = 1; col <= row; col++) {
            printf("*");
        }
        printf("\n");
    }

    return 0;
}
