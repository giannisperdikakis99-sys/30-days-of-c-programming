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

    if (choice == 1) {
        addMatrices(a, b, result);
    } else if (choice == 2) {
        multiplyMatrices(a, b, result);
    } else {
        printf("Invalid choice.\n");
        return 1;
    }

    printf("Result:\n");
    printMatrix(result);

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
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            printf("%4d", mat[r][c]);
        }
        printf("\n");
    }
}

void addMatrices(int a[][SIZE], int b[][SIZE], int result[][SIZE]) {
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            result[r][c] = a[r][c] + b[r][c];
        }
    }
}

void multiplyMatrices(int a[][SIZE], int b[][SIZE], int result[][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            result[i][j] = 0;
            for (int k = 0; k < SIZE; k++) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}
