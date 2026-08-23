#include <stdio.h>

#define SIZE 3

void printMatrix(int mat[][SIZE], int rows);

int main(void) {
    int matrix[SIZE][SIZE];

    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            printf("Enter value for [%d][%d]: ", r, c);
            scanf("%d", &matrix[r][c]);
        }
    }

    printMatrix(matrix, SIZE);

    return 0;
}

void printMatrix(int mat[][SIZE], int rows) {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < SIZE; c++) {
            printf("%4d", mat[r][c]);
        }
        printf("\n");
    }
}
