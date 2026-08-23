/*
 * Day 12 - Exercise 1
 *
 * Declare a 3x3 integer matrix. Read 9 values from the user, filling the
 * matrix row by row. Write a function `void printMatrix(int mat[][3], int
 * rows)` that prints it in a neatly aligned grid, then call it.
 */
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

    // TODO: call printMatrix(matrix, SIZE)

    return 0;
}

void printMatrix(int mat[][SIZE], int rows) {
    // TODO: print the matrix, one row per line, columns aligned
}
