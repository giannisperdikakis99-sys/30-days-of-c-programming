/*
 * Day 12 - Exercise 2
 *
 * Read a 3x3 matrix from the user. Write a function `int trace(int
 * mat[][3])` that returns the sum of the diagonal elements
 * (mat[0][0] + mat[1][1] + mat[2][2]), and print the result.
 */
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

    // TODO: call trace(matrix) and print the result

    return 0;
}

int trace(int mat[][SIZE]) {
    // TODO: return the sum of the diagonal elements
    return 0;
}
