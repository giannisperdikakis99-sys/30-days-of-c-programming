# Day 07: Loops — `while` / `do-while`

Up to now every program you've written runs each line exactly once. Real programs repeat work: reading input until the user quits, retrying until a value is valid, processing every item in a list. Loops are how you tell the computer "keep doing this until a condition changes," and `while` / `do-while` are the two most direct ways to express that in C.

## Learning objectives

- Write a `while` loop that repeats a block as long as a condition holds
- Write a `do-while` loop and explain how it differs from `while`
- Choose between `while` and `do-while` based on whether the body must run at least once
- Use `break` and `continue` to control loop execution
- Recognize and avoid infinite loops caused by a condition that never becomes false

## Concepts

### The `while` loop

A `while` loop checks its condition *before* each iteration. If the condition is false the very first time, the body never runs at all.

```c
#include <stdio.h>

int main(void) {
    int count = 1;

    while (count <= 5) {
        printf("count = %d\n", count);
        count++;
    }

    printf("Done.\n");
    return 0;
}
```

The pattern is always the same: initialize a variable before the loop, test it in the `while (...)`, and update it somewhere inside the body. Forget the update and the loop never ends.

### The `do-while` loop

A `do-while` loop checks its condition *after* running the body, so the body always executes at least once. This makes it a natural fit for input validation, where you need to ask the user something before you can check whether the answer was valid.

```c
#include <stdio.h>

int main(void) {
    int age;

    do {
        printf("Enter your age (0-120): ");
        scanf("%d", &age);
    } while (age < 0 || age > 120);

    printf("Age accepted: %d\n", age);
    return 0;
}
```

Notice the syntax difference: `do-while` ends with `while (condition);` — including the semicolon, which is easy to forget.

### `break` and `continue`

`break` exits the loop immediately, skipping any remaining iterations. `continue` skips the rest of the *current* iteration and jumps straight to the condition check.

```c
#include <stdio.h>

int main(void) {
    int n = 0;

    while (n < 10) {
        n++;
        if (n % 2 == 0) {
            continue; // skip printing even numbers
        }
        if (n == 9) {
            break;    // stop the loop entirely once we hit 9
        }
        printf("%d\n", n);
    }

    return 0;
}
```

### Intentional infinite loops

Sometimes you deliberately write a loop with no natural end condition and rely on `break` to exit — common in menu-driven programs.

```c
#include <stdio.h>

int main(void) {
    int choice;

    while (1) {
        printf("1) Say hi  2) Quit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Hi!\n");
        } else if (choice == 2) {
            break;
        }
    }

    printf("Goodbye.\n");
    return 0;
}
```

## Common pitfalls

- **Forgetting to update the loop variable**, which produces an infinite loop (`while (count <= 5)` with no `count++` inside).
- **Off-by-one errors** — using `<` when you meant `<=`, causing the loop to run one time too few or too many.
- **Forgetting the semicolon after `do-while`'s closing `while (condition);`** — this is a syntax error beginners hit constantly.
- **Reaching for `do-while` when `while` is what you actually need.** If it's ever wrong for the body to run once (e.g., the very first check might fail), use `while` instead.

## Exercises

1. **ex1.c** — Write a program that uses a `while` loop to print all numbers from 1 to `N` (read `N` from the user), then separately prints only the even numbers in that range.
2. **ex2.c** — Write a program that uses a `do-while` loop to repeatedly ask the user to guess a fixed secret number (e.g., 42), telling them "too high" or "too low" after each guess, and stops when they guess correctly.

## How to compile & run

```bash
gcc exercises/ex1.c -o ex1 && ./ex1
gcc exercises/ex2.c -o ex2 && ./ex2
```
