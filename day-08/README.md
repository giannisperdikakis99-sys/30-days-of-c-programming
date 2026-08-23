# Day 08: Loops — `for`

Yesterday you built repetition with `while` and `do-while`, which need you to manage the loop variable's initialization and update yourself, scattered across the code. The `for` loop packs all three parts — init, condition, update — into one line, which is why it's the loop of choice whenever you know in advance how many times you want to repeat something.

## Learning objectives

- Write a `for` loop and explain its three clauses (initialization, condition, update)
- Convert between `while` and `for` loops
- Nest `for` loops to work with grid-like or tabular data
- Use `break` and `continue` inside a `for` loop
- Build a small program that combines nested loops with formatted output

## Concepts

### Anatomy of a `for` loop

```c
#include <stdio.h>

int main(void) {
    for (int i = 1; i <= 5; i++) {
        printf("i = %d\n", i);
    }
    return 0;
}
```

The three clauses run in this order: `int i = 1` runs once, before anything else. Then, before every iteration, `i <= 5` is checked — if false, the loop ends. After each iteration's body finishes, `i++` runs, and the condition is checked again. This is exactly what our `while` loops from Day 07 were doing manually; `for` just puts it all in one place.

```c
// Day 07 style
int i = 1;
while (i <= 5) {
    printf("i = %d\n", i);
    i++;
}

// Day 08 style — equivalent, more compact
for (int i = 1; i <= 5; i++) {
    printf("i = %d\n", i);
}
```

Any of the three clauses can be left empty (`for (;;)` is an infinite loop), and you can declare the loop variable inside the parentheses, as above — that's the idiomatic C99+ style and what we use throughout this tutorial.

### Counting in different directions

```c
#include <stdio.h>

int main(void) {
    // count down
    for (int i = 10; i >= 1; i--) {
        printf("%d\n", i);
    }

    // step by 2
    for (int i = 0; i <= 20; i += 2) {
        printf("%d\n", i);
    }

    return 0;
}
```

### Nested `for` loops

A loop inside another loop is how you handle two-dimensional structure — rows and columns, grids, tables. The outer loop runs once per row; for each row, the inner loop runs completely.

```c
#include <stdio.h>

int main(void) {
    for (int row = 1; row <= 3; row++) {
        for (int col = 1; col <= 3; col++) {
            printf("(%d,%d) ", row, col);
        }
        printf("\n"); // move to the next line after each row
    }
    return 0;
}
```

### `break` and `continue` in `for` loops

They behave exactly as they did with `while`: `break` exits the nearest enclosing loop, `continue` skips to the next iteration's update-and-check step.

```c
#include <stdio.h>

int main(void) {
    for (int i = 1; i <= 20; i++) {
        if (i % 3 != 0) {
            continue; // only interested in multiples of 3
        }
        if (i > 15) {
            break;
        }
        printf("%d\n", i);
    }
    return 0;
}
```

## Common pitfalls

- **Modifying the loop variable inside the body** in addition to the `for` clause's own update — this usually causes skipped or repeated iterations and confuses readers.
- **Off-by-one mistakes** in the condition, especially when mixing `<` and `<=` across nested loops.
- **Reusing the same variable name for inner and outer loops** (e.g. `i` in both), which shadows or silently breaks the outer loop's counting.
- **Comparing loop counters with `==` instead of a range check**, e.g. `for (int i = 0; i != 10; i += 2)` when the increment could step past the target and never equal it.

## Exercises

1. **ex1.c** — Read an integer `N` and use a `for` loop to compute and print the sum of all integers from 1 to `N`.
2. **ex2.c** — Use a nested `for` loop to print a right triangle of stars, where the height is read from the user (e.g. height 4 prints `*`, `**`, `***`, `****` on separate lines).

## Mini-project: multiplication table generator

**mini_project.c** — Ask the user for a number `N` and print its multiplication table from 1×N to 10×N, nicely formatted in columns (e.g. `N x 1 = N`, `N x 2 = 2N`, ... `N x 10 = 10N`). As a bonus, extend it to print a full 10x10 multiplication grid using nested loops.

## How to compile & run

```bash
gcc exercises/ex1.c -o ex1 && ./ex1
gcc exercises/ex2.c -o ex2 && ./ex2
gcc exercises/mini_project.c -o mini_project && ./mini_project
```
