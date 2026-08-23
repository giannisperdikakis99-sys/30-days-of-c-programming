/*
 * Day 12 - Mini Project: Matrix operations (add / multiply)
 *
 * 1. Read two 2x2 matrices from the user (function: readMatrix).
 * 2. Let the user choose: 1) Add  2) Multiply
 * 3. Compute the result with the corresponding function and print it
 *    (function: printMatrix).
 */
#include <stdio.h>

#define SIZE 2

void readMatrix(int mat[][SIZE]);
void printMatrix(int mat[][SIZE]);
void addMatrices(int a[][SIZE], int b[][SIZE], int result[][SIZE]);
void multiplyMatrices(int a[][SIZE], int b[][SIZE], int result[][SIZE]);

int main(void) {
    int a[SIZE][SIZE], b[SIZE][SIZE], result[SIZE][SIZE];
    int choice = 0;

    printf("Enter matrix A:\n");
    readMatrix(a);
    printf("Enter matrix B:\n");
    readMatrix(b);

    printf("1) Add  2) Multiply\nChoice: ");
    scanf("%d", &choice);

    // TODO: call addMatrices or multiplyMatrices based on choice,
    //       then printMatrix(result)

    return 0;
}

void readMatrix(int mat[][SIZE]) {
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            printf("  [%d][%d]: ", r, c);
            scanf("%d", &mat[r][c]);
        }
    }
}

void printMatrix(int mat[][SIZE]) {
    // TODO: print the matrix, one row per line, columns aligned
}

void addMatrices(int a[][SIZE], int b[][SIZE], int result[][SIZE]) {
    // TODO: result[r][c] = a[r][c] + b[r][c] for every cell
}

void multiplyMatrices(int a[][SIZE], int b[][SIZE], int result[][SIZE]) {
    // TODO: standard matrix multiplication (see README for the formula)
}
