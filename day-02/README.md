# Day 02: Variables and Data Types

Every meaningful program needs to store and manipulate data, and in C that means understanding variables and the fixed set of types the language gives you. Because C is statically typed, the compiler needs to know exactly what kind of data each variable holds and how much memory it needs — get this right and you unlock precise control over your program's behavior and performance.

## Learning objectives

- Declare and initialize variables using C's basic data types
- Understand the difference between `int`, `float`, `double`, `char`, and `_Bool`
- Use `sizeof` to inspect how much memory a type occupies
- Understand type ranges and why choosing the right type matters
- Perform basic type conversions (implicit and explicit casting)

## Concepts

### Declaring variables

A variable declaration tells the compiler a name and a type. You can declare and initialize in one step:

```c
#include <stdio.h>

int main(void)
{
    int age = 25;
    float height = 1.78f;
    char grade = 'A';

    printf("Age: %d\n", age);
    printf("Height: %.2f\n", height);
    printf("Grade: %c\n", grade);

    return 0;
}
```

Notice each type has a matching `printf` format specifier: `%d` for `int`, `%f` for `float`/`double`, `%c` for `char`.

### The basic data types

| Type     | Typical size | Holds                          | Example literal |
|----------|--------------|---------------------------------|------------------|
| `int`    | 4 bytes      | whole numbers                  | `42`             |
| `float`  | 4 bytes      | single-precision decimals      | `3.14f`          |
| `double` | 8 bytes      | double-precision decimals      | `3.14159`        |
| `char`   | 1 byte       | a single character              | `'A'`            |
| `_Bool`  | 1 byte       | true (1) or false (0)          | `1` / `0`        |

Sizes are not guaranteed by the C standard — they depend on the platform — which is why we use `sizeof` to check rather than assume.

```c
#include <stdio.h>

int main(void)
{
    printf("int:    %zu bytes\n", sizeof(int));
    printf("float:  %zu bytes\n", sizeof(float));
    printf("double: %zu bytes\n", sizeof(double));
    printf("char:   %zu bytes\n", sizeof(char));
    return 0;
}
```

`sizeof` returns a `size_t`, so we print it with `%zu`.

### Booleans in C

Standard C89/C90 has no built-in boolean type — `0` is false and anything nonzero is true. C99 introduced `_Bool` and the `<stdbool.h>` header, which gives you the friendlier `bool`, `true`, and `false` names:

```c
#include <stdio.h>
#include <stdbool.h>

int main(void)
{
    bool is_learning = true;
    printf("Still learning C: %d\n", is_learning);
    return 0;
}
```

### Constants

Use `const` to declare a variable whose value cannot change after initialization, or `#define` for a preprocessor constant:

```c
const double PI = 3.14159;
#define MAX_STUDENTS 30
```

### Type conversion

C will **implicitly convert** between compatible numeric types when needed, but this can lose precision. You can also convert explicitly with a **cast**:

```c
#include <stdio.h>

int main(void)
{
    int total = 7;
    int count = 2;

    double average_wrong = total / count;          // integer division: 3
    double average_right = (double)total / count;   // 3.5

    printf("Wrong: %.1f\n", average_wrong);
    printf("Right: %.1f\n", average_right);
    return 0;
}
```

## Common pitfalls

- **Integer division surprises**: `7 / 2` evaluates to `3`, not `3.5`, because both operands are `int`. Cast at least one operand to `double` if you need a fractional result.
- **Using the wrong format specifier**: printing a `double` with `%d` (or vice versa) produces garbage output — the specifier must match the type.
- **Uninitialized variables**: a declared-but-not-initialized local variable holds an indeterminate value, not `0`. Always initialize before use.
- **Assuming type sizes**: don't hard-code "an int is always 4 bytes" in portable code — use `sizeof` when it matters.

## Exercises

1. **ex1.c** — Declare variables for a person's name-initial (`char`), age (`int`), height in meters (`float`), and whether they are a student (`bool`). Print all four with appropriate format specifiers.
2. **ex2.c** — Use `sizeof` to print the size in bytes of `int`, `float`, `double`, `char`, and `long`. Then declare two `int` variables, divide them with integer division and with a cast to `double`, and print both results to show the difference.

## How to compile & run

```bash
gcc exercises/ex1.c -o ex1 && ./ex1
gcc exercises/ex2.c -o ex2 && ./ex2
```
