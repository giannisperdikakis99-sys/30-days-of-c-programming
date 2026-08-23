# Day 21: Multi-file Programs & Header Files

Every program you've written so far has lived in a single `.c` file. Real C projects don't — they're split across many files so that related code can be grouped, compiled independently, and reused. Today you'll learn how to split a program into a header (`.h`) that declares an interface and one or more `.c` files that implement and use it, which is the backbone of how virtually all non-trivial C software is organized.

## Learning objectives

- Explain the difference between a *declaration* and a *definition* in C.
- Write a header file (`.h`) that declares functions, and an implementation file (`.c`) that defines them.
- Use `#include` correctly for local headers (`"..."`) versus standard library headers (`<...>`).
- Prevent double-inclusion problems with include guards.
- Compile a program made of multiple `.c` files into a single executable.

## Concepts

### Declarations vs. definitions

A **declaration** tells the compiler "this function/variable exists, here's its type" without providing the actual code. A **definition** provides the real implementation. Splitting these apart is what makes multi-file programs possible: a header file holds declarations, so any `.c` file that includes it knows how to *call* the function, while exactly one `.c` file holds the definition.

```c
/* declaration (what goes in a header) */
int add(int a, int b);

/* definition (what goes in a .c file) */
int add(int a, int b) {
    return a + b;
}
```

### Anatomy of a header file

A header typically declares functions (and sometimes types, constants, or `extern` variables) that other files need. It should **not** contain function *definitions* (with a body) for ordinary functions, or you'll get "multiple definition" errors when more than one `.c` file includes it.

```c
/* mymath.h */
#ifndef MYMATH_H
#define MYMATH_H

int add(int a, int b);
int subtract(int a, int b);

#endif /* MYMATH_H */
```

```c
/* mymath.c */
#include "mymath.h"

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}
```

```c
/* main.c */
#include <stdio.h>
#include "mymath.h"

int main(void) {
    printf("3 + 4 = %d\n", add(3, 4));
    printf("3 - 4 = %d\n", subtract(3, 4));
    return 0;
}
```

Notice the two include styles: `#include <stdio.h>` uses angle brackets for standard library headers, while `#include "mymath.h"` uses quotes for your own project headers (the compiler looks in the current directory first for quoted includes).

### Include guards

If two files both `#include "mymath.h"`, and `mymath.h` in turn gets included twice by the same translation unit (directly and indirectly, which happens often as programs grow), the compiler would see the declarations twice — and if the header ever contains type definitions, a *second* definition of the same type is an error. The `#ifndef`/`#define`/`#endif` pattern (an **include guard**) prevents this: the first time the header is included, `MYMATH_H` isn't defined yet, so its contents are processed and `MYMATH_H` gets defined; any later inclusion in the same file sees `MYMATH_H` already defined and skips the contents entirely.

```c
#ifndef MYMATH_H
#define MYMATH_H

/* header contents here */

#endif /* MYMATH_H */
```

Many compilers also support `#pragma once` as a shorter, non-standard alternative — but the `#ifndef` guard works everywhere and is worth knowing.

### Compiling multiple files together

You can hand `gcc` several `.c` files at once and it will compile and link them into one executable:

```bash
gcc main.c mymath.c -o myprogram
```

or, using a wildcard for everything in a folder:

```bash
gcc *.c -o myprogram
```

Each `.c` file is compiled separately into an object file behind the scenes, and the linker stitches them together, resolving calls like `add()` in `main.c` to the definition in `mymath.c`. If you forget to pass `mymath.c` to `gcc`, you'll get a "linker error" (something like `undefined reference to 'add'`) — the header only told the compiler the function *exists*, not where its code lives.

### Sharing constants and types

Headers aren't just for functions — they're also the natural place to put `#define` constants, `typedef`s, `struct`/`enum` definitions, and anything else multiple `.c` files need to agree on.

```c
/* shapes.h */
#ifndef SHAPES_H
#define SHAPES_H

typedef struct {
    double width;
    double height;
} Rectangle;

double rectangle_area(Rectangle r);

#endif
```

## Common pitfalls

- **Defining a function's body in a header** (not just declaring it). If two `.c` files include that header, you'll get a "multiple definition" linker error.
- **Forgetting the include guard**, which can cause "redefinition" errors once headers start including other headers.
- **Forgetting to pass every `.c` file to `gcc`.** Including a header only satisfies the *compiler*; the *linker* still needs the corresponding `.c` file compiled in, or you'll get "undefined reference" errors.
- **Using `<...>` instead of `"..."` for your own headers** (or vice versa). Quotes tell the compiler to check the local project directory first; angle brackets are meant for system/library headers.

## Exercises

Unlike previous days, each exercise here is a small **multi-file program** in its own subfolder, containing a header, an implementation file, and a `main.c` that uses it.

1. **`ex1/`** — A `mymath` module (`mymath.h` + `mymath.c`) providing `add`, `subtract`, and `multiply` functions, used from `main.c`.
2. **`ex2/`** — A `stringutils` module (`stringutils.h` + `stringutils.c`) providing a function to count vowels in a string and a function to reverse a string in place, used from `main.c`.

## How to compile & run

```bash
gcc exercises/ex1/*.c -o ex1 && ./ex1
gcc exercises/ex2/*.c -o ex2 && ./ex2
```
