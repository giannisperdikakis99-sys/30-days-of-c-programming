# Day 04: Input & Output (printf/scanf)

So far every program has used hard-coded values, which makes for pretty static software. Today you'll learn to read input from the user with `scanf`, which turns your programs from fixed scripts into interactive tools — and you'll put it to work in this course's first mini-project, a simple command-line calculator.

## Learning objectives

- Read different types of input from the keyboard using `scanf`
- Understand format specifiers for both `printf` and `scanf`
- Understand why `scanf` needs the address-of operator (`&`)
- Format output precisely (width, precision, alignment)
- Build a small interactive program that combines input, computation, and output

## Concepts

### Reading input with scanf

`scanf` reads formatted input from standard input (the keyboard). It needs to know the **address** of the variable to store into, so you prefix most variables with `&`:

```c
#include <stdio.h>

int main(void)
{
    int age;

    printf("Enter your age: ");
    scanf("%d", &age);

    printf("You are %d years old.\n", age);

    return 0;
}
```

- `%d` reads an integer.
- `&age` gives `scanf` the memory address of `age` so it can write into it.

### Format specifiers cheat sheet

| Specifier | Type            |
|-----------|------------------|
| `%d`      | `int`            |
| `%f`      | `float` (with `scanf`) / `float` or `double` (with `printf`) |
| `%lf`     | `double` (with `scanf` — required, unlike printf) |
| `%c`      | `char`           |
| `%s`      | string (`char[]`)|
| `%zu`     | `size_t`         |

Note the asymmetry: with `printf`, both `float` and `double` use `%f`. With `scanf`, you must use `%f` for a `float*` and `%lf` for a `double*` — this is a very common source of bugs.

```c
#include <stdio.h>

int main(void)
{
    double price;

    printf("Enter a price: ");
    scanf("%lf", &price);

    printf("Price entered: %.2f\n", price);

    return 0;
}
```

### Reading characters and strings

```c
#include <stdio.h>

int main(void)
{
    char initial;
    char name[50];

    printf("Enter your initial: ");
    scanf(" %c", &initial);   // note the leading space, see pitfalls below

    printf("Enter your name (no spaces): ");
    scanf("%s", name);        // no & needed: an array already decays to an address

    printf("Initial: %c, Name: %s\n", initial, name);

    return 0;
}
```

### Formatting output

`printf` supports width and precision modifiers for cleaner output:

```c
#include <stdio.h>

int main(void)
{
    double pi = 3.14159265;

    printf("%.2f\n", pi);     // 3.14  - two decimal places
    printf("%8.2f\n", pi);    // "    3.14" - width 8, right-aligned
    printf("%-8.2f|\n", pi);  // "3.14    |" - left-aligned in width 8

    return 0;
}
```

## Common pitfalls

- **Forgetting `&` before a variable in `scanf`** — `scanf("%d", age)` (missing `&`) compiles with a warning but corrupts memory at runtime. Always double-check.
- **Mixing up `%f` and `%lf` in `scanf`** — using `%f` for a `double` variable reads garbage; `scanf` requires `%lf` for `double`, unlike `printf`.
- **Leftover newline in the input buffer** — after `scanf("%d", &n)`, a trailing `\n` remains in the buffer and can be immediately "read" by the next `scanf("%c", ...)`. Fix this by adding a leading space before `%c`, e.g. `scanf(" %c", &ch)`.
- **Not checking `scanf`'s return value** — `scanf` returns the number of items successfully read; ignoring it means malformed input can silently leave variables uninitialized.

## Exercises

1. **ex1.c** — Prompt the user for their name (a single word) and age, then print a sentence combining both, e.g. "Hello Alex, you are 25 years old."
2. **ex2.c** — Prompt the user for two `double` values, then print their sum, difference, and average, each formatted to two decimal places.

## Mini-project: Simple calculator

**mini_project.c** — Build a simple calculator: prompt the user for two numbers and an operator character (`+`, `-`, `*`, or `/`), then print the result. Handle division by zero with a friendly error message instead of crashing.

## How to compile & run

```bash
gcc exercises/ex1.c -o ex1 && ./ex1
gcc exercises/ex2.c -o ex2 && ./ex2
gcc exercises/mini_project.c -o calculator && ./calculator
```
