# Day 03: Operators and Expressions

Operators are the verbs of C — they're how you combine variables and literals into meaningful computations. Today you'll go beyond simple arithmetic and learn the relational, logical, and assignment operators that let your programs make comparisons and build more complex expressions, which is the foundation for the control-flow topics coming up next.

## Learning objectives

- Use arithmetic operators (`+ - * / %`) correctly, including integer vs. floating-point behavior
- Use relational operators (`== != < > <= >=`) to compare values
- Use logical operators (`&& || !`) to combine boolean conditions
- Understand compound assignment (`+= -= *= /=`) and increment/decrement (`++ --`)
- Understand operator precedence and when to use parentheses

## Concepts

### Arithmetic operators

```c
#include <stdio.h>

int main(void)
{
    int a = 17;
    int b = 5;

    printf("a + b = %d\n", a + b);
    printf("a - b = %d\n", a - b);
    printf("a * b = %d\n", a * b);
    printf("a / b = %d\n", a / b);   // integer division -> 3
    printf("a %% b = %d\n", a % b);  // remainder -> 2

    return 0;
}
```

The `%` (modulo) operator only works on integer types and returns the remainder of division. Note that `%%` is needed inside a `printf` format string to print a literal `%` character.

### Relational operators

Relational operators compare two values and produce `1` (true) or `0` (false):

```c
#include <stdio.h>

int main(void)
{
    int x = 10, y = 20;

    printf("x == y: %d\n", x == y);
    printf("x != y: %d\n", x != y);
    printf("x < y:  %d\n", x < y);
    printf("x >= y: %d\n", x >= y);

    return 0;
}
```

A very common beginner mistake is confusing `=` (assignment) with `==` (comparison) — more on that below.

### Logical operators

Logical operators combine boolean-like expressions:

```c
#include <stdio.h>

int main(void)
{
    int age = 20;
    int has_id = 1;

    if (age >= 18 && has_id) {
        printf("Allowed entry.\n");
    }

    if (age < 13 || age > 65) {
        printf("Eligible for discount.\n");
    } else {
        printf("Standard price.\n");
    }

    printf("Negation: %d\n", !has_id);

    return 0;
}
```

`&&` (logical AND) is true only if both sides are true. `||` (logical OR) is true if at least one side is true. `!` (logical NOT) flips a value. C also **short-circuits**: in `a && b`, if `a` is false, `b` is never evaluated.

### Compound assignment and increment/decrement

```c
#include <stdio.h>

int main(void)
{
    int score = 10;

    score += 5;   // same as score = score + 5
    score -= 2;   // score = score - 2
    score *= 3;   // score = score * 3
    printf("Score: %d\n", score);

    int counter = 0;
    counter++;    // post-increment, counter becomes 1
    ++counter;    // pre-increment, counter becomes 2
    printf("Counter: %d\n", counter);

    return 0;
}
```

`counter++` and `++counter` both increment `counter` by 1; they only differ when the *result of the expression itself* is used elsewhere (e.g. `int x = counter++;` vs `int x = ++counter;`).

### Operator precedence

Just like in math, `*` and `/` bind tighter than `+` and `-`, and comparisons bind looser than arithmetic. When in doubt, use parentheses to make your intent explicit rather than relying on memorized precedence rules:

```c
int result = 2 + 3 * 4;       // 14, not 20
int clearer = 2 + (3 * 4);    // same result, easier to read
```

## Common pitfalls

- **Using `=` instead of `==`** in a comparison — `if (x = 5)` assigns `5` to `x` and is always true, instead of comparing. Most compilers warn about this; never ignore that warning.
- **Integer division truncation** — `5 / 2` is `2`, not `2.5`. Cast to `double` if you need a fractional result.
- **Using `%` on floating-point types** — the modulo operator requires integer operands; use `fmod()` from `<math.h>` for floats/doubles.
- **Relying on precedence instead of parentheses** in complex expressions — it compiles fine but hurts readability and invites bugs.

## Exercises

1. **ex1.c** — Given two integers, print the results of all six arithmetic operators (`+ - * / %`, plus one floating-point division using a cast).
2. **ex2.c** — Given a person's age and whether they hold a valid ticket (`0`/`1`), use logical operators to decide and print whether they can enter a concert (must be 16+ AND have a ticket).

## How to compile & run

```bash
gcc exercises/ex1.c -o ex1 && ./ex1
gcc exercises/ex2.c -o ex2 && ./ex2
```
