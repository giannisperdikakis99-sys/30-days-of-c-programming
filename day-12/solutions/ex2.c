#include <stdio.h>

#define SIZE 3

int trace(int mat[][SIZE]);

int main(void) {
    int matrix[SIZE][SIZE];

    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            printf("Enter value for [%d][%d]: ", r, c);
            scanf("%d", &matrix[r][c]);
        }
    }

    printf("Trace = %d\n", trace(matrix));

    return 0;
}

int trace(int mat[][SIZE]) {
    int sum = 0;
    for (int i = 0; i < SIZE; i++) {
        sum += mat[i][i];
    }
    return sum;
}
