# Day 12: Arrays (2D) & matrices

A 1D array is a single row of values. Plenty of real data is naturally grid-shaped instead — a spreadsheet, a chessboard, a black-and-white image, a mathematical matrix. C lets you declare arrays with two (or more) dimensions to model exactly that, and the nested loops you learned on Day 08 are precisely the tool for walking across rows and columns.

## Learning objectives

- Declare and initialize a 2D array and understand how it's laid out in memory (row-major order)
- Use nested `for` loops to fill, read, and print a 2D array
- Pass a 2D array to a function, and understand why the column count must be fixed at compile time (for the simple style used here)
- Implement basic matrix operations: addition and multiplication
- Recognize the difference between a matrix's number of rows/columns and validate compatible dimensions before combining two matrices

## Concepts

### Declaring and initializing a 2D array

```c
#include <stdio.h>

int main(void) {
    int grid[2][3]; // 2 rows, 3 columns

    int matrix[2][3] = {
        {1, 2, 3},
        {4, 5, 6}
    };

    printf("%d\n", matrix[0][0]); // 1 -- row 0, col 0
    printf("%d\n", matrix[1][2]); // 6 -- row 1, col 2

    grid[0][0] = 10; // assign a single cell

    return 0;
}
```

Think of the first index as "which row" and the second as "which column." Under the hood, C stores a 2D array **row by row** in one contiguous block of memory (row-major order) — row 0's elements, then row 1's, and so on.

### Filling and printing with nested loops

```c
#include <stdio.h>

#define ROWS 3
#define COLS 3

int main(void) {
    int matrix[ROWS][COLS];

    // fill: matrix[r][c] = r * COLS + c
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            matrix[r][c] = r * COLS + c;
        }
    }

    // print, row by row
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            printf("%3d", matrix[r][c]);
        }
        printf("\n"); // newline after each row
    }

    return 0;
}
```

The outer loop walks rows, the inner loop walks columns within the current row — the same pattern you used for the multiplication grid on Day 08.

### Passing a 2D array to a function

For a fixed-size 2D array, the function signature must specify the number of *columns* (every dimension after the first), because the compiler needs it to compute each row's memory offset. The number of rows can be passed separately as a normal parameter.

```c
#include <stdio.h>

#define COLS 3

void printMatrix(int mat[][COLS], int rows) {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < COLS; c++) {
            printf("%3d", mat[r][c]);
        }
        printf("\n");
    }
}

int main(void) {
    int m[2][COLS] = {{1, 2, 3}, {4, 5, 6}};
    printMatrix(m, 2);
    return 0;
}
```

This tutorial sticks to this fixed-column style, using `#define` constants for matrix dimensions — it's the simplest way to work with 2D arrays before we cover dynamic memory (Day 17).

### Matrix addition

Two matrices can be added only if they have the same number of rows and the same number of columns; you simply add corresponding cells.

```c
#include <stdio.h>

#define ROWS 2
#define COLS 2

void addMatrices(int a[][COLS], int b[][COLS], int result[][COLS], int rows) {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < COLS; c++) {
            result[r][c] = a[r][c] + b[r][c];
        }
    }
}

int main(void) {
    int a[ROWS][COLS] = {{1, 2}, {3, 4}};
    int b[ROWS][COLS] = {{5, 6}, {7, 8}};
    int sum[ROWS][COLS];

    addMatrices(a, b, sum, ROWS);

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            printf("%3d", sum[r][c]);
        }
        printf("\n");
    }
    return 0;
}
```

### Matrix multiplication

Matrix multiplication is stricter and more involved: to multiply an `A (m x n)` by a `B (n x p)`, the number of columns in `A` must match the number of rows in `B`, and each cell of the `m x p` result is a sum of products — this needs a *third* nested loop.

```c
result[i][j] = sum over k of (a[i][k] * b[k][j])
```

```c
#include <stdio.h>

#define M 2
#define N 2
#define P 2

void multiplyMatrices(int a[][N], int b[][P], int result[][P]) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < P; j++) {
            result[i][j] = 0;
            for (int k = 0; k < N; k++) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}
```

## Common pitfalls

- **Mixing up row and column indices** — `matrix[row][col]`, not the other way around; a transposed access is a very common bug.
- **Passing a 2D array to a function without fixing the column count in the parameter type** — `int mat[][COLS]` is required (or the row count too); `int mat[][]` will not compile.
- **Trying to add or multiply matrices with incompatible dimensions** — always check rows/columns match the operation's rules before combining them.
- **Off-by-one errors multiplied across two loops** — a mistake in either the row or column bound now affects an entire row or column instead of a single value, and is easy to miss when eyeballing output.

## Exercises

1. **ex1.c** — Declare a 3x3 integer matrix, fill it by reading 9 values from the user (row by row), then write a function to print it in a neatly aligned grid.
2. **ex2.c** — Given a 3x3 matrix (hard-code some values or read them from the user), write a function `int trace(int mat[][3])` that returns the sum of the diagonal elements (`mat[0][0] + mat[1][1] + mat[2][2]`), and print the result.

## Mini-project: matrix operations (add / multiply)

**mini_project.c** — Read two 2x2 matrices from the user, then let them choose to (1) add the matrices or (2) multiply them, and print the resulting matrix neatly formatted. Structure the program with separate functions for reading a matrix, adding two matrices, multiplying two matrices, and printing a matrix.

## How to compile & run

```bash
gcc exercises/ex1.c -o ex1 && ./ex1
gcc exercises/ex2.c -o ex2 && ./ex2
gcc exercises/mini_project.c -o mini_project && ./mini_project
```
