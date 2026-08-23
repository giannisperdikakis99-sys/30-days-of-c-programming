# Day 06: Control Flow — switch

When you find yourself writing a long chain of `else if` statements that all compare the *same* variable against different constant values, C offers a cleaner alternative: the `switch` statement. It's especially common for menu systems, parsing single characters or codes, and other "pick one of several known cases" situations.

## Learning objectives

- Understand the syntax and structure of a `switch` statement
- Correctly use `break` to prevent unintended fall-through
- Use `default` to handle unmatched cases
- Recognize when fall-through is intentional and useful
- Know when to prefer `switch` over `if`/`else if` chains (and when not to)

## Concepts

### Basic switch syntax

```c
#include <stdio.h>

int main(void)
{
    int day = 3;

    switch (day) {
        case 1:
            printf("Monday\n");
            break;
        case 2:
            printf("Tuesday\n");
            break;
        case 3:
            printf("Wednesday\n");
            break;
        default:
            printf("Some other day\n");
            break;
    }

    return 0;
}
```

`switch` evaluates `day` once, then jumps directly to the matching `case` label. Each `case` value must be a **constant** integer or character expression — you cannot `switch` on a `double`, and you cannot use variables as case labels.

### Why break matters

Without `break`, execution "falls through" into the next case, running its code too. This is legal C, but forgetting `break` by accident is one of the most common `switch` bugs:

```c
#include <stdio.h>

int main(void)
{
    int n = 1;

    switch (n) {
        case 1:
            printf("one\n");
            // no break here! falls through
        case 2:
            printf("two\n");
            break;
        default:
            printf("other\n");
    }

    return 0;
}
```

This prints **both** "one" and "two", because there's no `break` after case 1. Always add `break` unless fall-through is exactly what you want.

### Intentional fall-through

Sometimes you deliberately want multiple case labels to share the same code — this is a legitimate and common pattern:

```c
#include <stdio.h>

int main(void)
{
    char grade = 'B';

    switch (grade) {
        case 'A':
        case 'B':
        case 'C':
            printf("Passing grade\n");
            break;
        case 'D':
        case 'F':
            printf("Failing grade\n");
            break;
        default:
            printf("Invalid grade\n");
            break;
    }

    return 0;
}
```

Here `'A'`, `'B'`, and `'C'` all share the "Passing grade" branch because there's no `break` between the case labels themselves — only after the shared code.

### switch on characters

`switch` works just as well on `char` values, which is handy for simple menus:

```c
#include <stdio.h>

int main(void)
{
    char choice;

    printf("Choose (a/b/c): ");
    scanf(" %c", &choice);

    switch (choice) {
        case 'a':
            printf("You chose A\n");
            break;
        case 'b':
            printf("You chose B\n");
            break;
        case 'c':
            printf("You chose C\n");
            break;
        default:
            printf("Unknown choice\n");
            break;
    }

    return 0;
}
```

## Common pitfalls

- **Forgetting `break`** — causes unintended fall-through into the next case, one of the most common `switch` bugs in C.
- **Missing a `default` case** — unmatched values silently do nothing, which can hide bugs. Always include a `default`, even if it's just an error message.
- **Trying to `switch` on a non-constant expression or on floating-point types** — `switch` only accepts integer or character expressions, and each `case` label must be a compile-time constant.
- **Duplicate case labels** — the compiler will reject a `switch` with the same case value listed twice.

## Exercises

1. **ex1.c** — Read an integer from 1–7 from the user and print the corresponding day-of-week name using a `switch` statement, with a `default` case for out-of-range input.
2. **ex2.c** — Build a simple menu: read a single character representing an operation (`'a'` for add, `'s'` for subtract, `'m'` for multiply) on two fixed numbers, and print the result using a `switch` statement.

## How to compile & run

```bash
gcc exercises/ex1.c -o ex1 && ./ex1
gcc exercises/ex2.c -o ex2 && ./ex2
```
