# Day 05: Control Flow — if/else

Real programs rarely run the same sequence of statements every time — they need to make decisions. The `if`/`else` family of statements is how C branches based on conditions, using the relational and logical operators you learned on Day 03. Mastering this is the gateway to writing programs that actually respond to different inputs and situations.

## Learning objectives

- Write single-branch `if` statements
- Write two-way branches with `if`/`else`
- Chain multiple conditions with `else if`
- Nest `if` statements to express more complex logic
- Recognize when the ternary operator (`?:`) is a good shorthand for simple if/else

## Concepts

### The basic if statement

```c
#include <stdio.h>

int main(void)
{
    int temperature = 35;

    if (temperature > 30) {
        printf("It's hot today.\n");
    }

    return 0;
}
```

The code inside `{ }` only runs when the condition inside `()` evaluates to true (nonzero). If the condition is false, the block is skipped entirely.

### if/else

```c
#include <stdio.h>

int main(void)
{
    int number = 7;

    if (number % 2 == 0) {
        printf("%d is even.\n", number);
    } else {
        printf("%d is odd.\n", number);
    }

    return 0;
}
```

### Chaining with else if

When you have more than two possible outcomes, chain conditions with `else if`. C checks each condition top to bottom and stops at the first one that's true:

```c
#include <stdio.h>

int main(void)
{
    int score = 82;

    if (score >= 90) {
        printf("Grade: A\n");
    } else if (score >= 80) {
        printf("Grade: B\n");
    } else if (score >= 70) {
        printf("Grade: C\n");
    } else {
        printf("Grade: F\n");
    }

    return 0;
}
```

### Nesting if statements

You can put an `if` inside another `if` to check a second condition only when the first is already true:

```c
#include <stdio.h>

int main(void)
{
    int age = 20;
    int has_license = 1;

    if (age >= 18) {
        if (has_license) {
            printf("You may drive.\n");
        } else {
            printf("You need a license first.\n");
        }
    } else {
        printf("You're too young to drive.\n");
    }

    return 0;
}
```

Often, nested conditions can be simplified with `&&`/`||` — compare the version above to `if (age >= 18 && has_license)`, which is flatter and easier to read for this simple case.

### The ternary operator

For simple "pick one of two values" logic, the ternary operator `condition ? value_if_true : value_if_false` is a concise alternative to a full if/else:

```c
#include <stdio.h>

int main(void)
{
    int number = 4;
    const char *parity = (number % 2 == 0) ? "even" : "odd";

    printf("%d is %s.\n", number, parity);

    return 0;
}
```

## Common pitfalls

- **Using `=` instead of `==`** inside the condition — `if (x = 0)` assigns and is always false; watch for compiler warnings about this.
- **Dangling else / missing braces** — omitting `{ }` around a single statement works, but if you later add a second statement without adding braces, only the first line is actually part of the `if`. Prefer always using braces.
- **Redundant comparisons with booleans** — writing `if (is_valid == 1)` instead of the simpler and idiomatic `if (is_valid)`.
- **Overly deep nesting** — many nested `if`s are hard to read; look for opportunities to flatten with `else if`, early `return`, or combined logical conditions.

## Exercises

1. **ex1.c** — Read an integer from the user and print whether it is positive, negative, or zero.
2. **ex2.c** — Read a year from the user and print whether it is a leap year. (A year is a leap year if it's divisible by 4, except centuries, which must be divisible by 400.)

## How to compile & run

```bash
gcc exercises/ex1.c -o ex1 && ./ex1
gcc exercises/ex2.c -o ex2 && ./ex2
```
