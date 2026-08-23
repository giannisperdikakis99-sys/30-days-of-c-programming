# Day 22: Preprocessor & Macros

Before your code is even compiled, it passes through the **preprocessor** — a text-substitution pass that handles `#include`, `#define`, and conditional compilation. You've already been using it (every `#include` is a preprocessor directive), but today you'll learn to write your own macros, understand their pitfalls, and use conditional compilation to include or exclude code at build time.

## Learning objectives

- Explain what the preprocessor does and when it runs, relative to compilation.
- Define and use object-like macros (constants) and function-like macros.
- Use parentheses correctly in macros to avoid operator-precedence bugs.
- Use conditional compilation (`#ifdef`, `#ifndef`, `#if`/`#else`/`#endif`) to include or exclude code.
- Use built-in macros like `__FILE__` and `__LINE__` for debugging.

## Concepts

### What the preprocessor does

The preprocessor runs before the compiler proper and performs purely textual substitution: it expands `#include` directives by pasting in file contents, replaces macro names with their definitions, and strips out code inside failed `#if`/`#ifdef` blocks. By the time the actual C compiler sees your code, all of this has already happened — the compiler never sees a `#define` at all, only the expanded result.

### Object-like macros (constants)

The simplest macro is a name that expands to a fixed piece of text — commonly used for constants:

```c
#include <stdio.h>

#define MAX_STUDENTS 30
#define PI 3.14159

int main(void) {
    printf("max students: %d\n", MAX_STUDENTS);
    printf("circle area (r=2): %f\n", PI * 2 * 2);
    return 0;
}
```

This is purely textual: every occurrence of `MAX_STUDENTS` in the source is replaced with `30` before compilation. Unlike a `const int`, a macro has no type and doesn't occupy memory — it simply doesn't exist anymore once compiled.

### Function-like macros

Macros can also take arguments, behaving a bit like inline functions:

```c
#define SQUARE(x) ((x) * (x))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

int main(void) {
    int result = SQUARE(5);         /* expands to ((5) * (5)) */
    int bigger = MAX(3, 7);         /* expands to ((3) > (7) ? (3) : (7)) */
    printf("%d %d\n", result, bigger);
    return 0;
}
```

### Why the extra parentheses matter

Because macro expansion is pure text substitution, forgetting parentheses can silently break the intended meaning through normal operator precedence:

```c
#define BAD_SQUARE(x) x * x

int main(void) {
    int r = BAD_SQUARE(1 + 2);   /* expands to: 1 + 2 * 1 + 2  ==  1 + 2 + 2 == 5, not 9! */
    printf("%d\n", r);
    return 0;
}
```

`BAD_SQUARE(1 + 2)` expands to `1 + 2 * 1 + 2`, which evaluates to `5` due to `*` binding tighter than `+`, not the `9` you'd expect from squaring `3`. Wrapping every parameter use — and the whole expansion — in parentheses (as in `SQUARE` above) avoids this class of bug.

### Multi-statement macros: `do { ... } while (0)`

If a function-like macro needs to expand to multiple statements, wrap it in `do { ... } while (0)` so it behaves like a single statement and works correctly inside an `if` without braces:

```c
#define LOG_ERROR(msg) do { \
    fprintf(stderr, "ERROR: %s\n", msg); \
} while (0)

int main(void) {
    int failed = 1;
    if (failed)
        LOG_ERROR("something went wrong");   /* works correctly with or without braces */
    return 0;
}
```

### Conditional compilation

`#ifdef`, `#ifndef`, `#if`, `#else`, and `#endif` let you include or exclude blocks of code at compile time, based on whether a macro is defined (or has a particular value). This is how header guards work (Day 21), and it's also used for platform-specific code and debug builds.

```c
#include <stdio.h>

#define DEBUG 1

int main(void) {
#if DEBUG
    printf("debug mode: extra logging enabled\n");
#endif

#ifndef NDEBUG
    printf("assertions are active\n");
#endif

    printf("program running normally\n");
    return 0;
}
```

You can also define macros from the command line without editing the source, e.g. `gcc -DDEBUG=1 file.c`.

### Built-in macros

The preprocessor predefines some useful macros for debugging and diagnostics:

```c
#include <stdio.h>

int main(void) {
    printf("This is %s, line %d, compiled on %s\n", __FILE__, __LINE__, __DATE__);
    return 0;
}
```

`__FILE__` and `__LINE__` are especially handy inside your own error-reporting or assertion macros, since they capture *where the macro was used*, not where it was defined.

## Common pitfalls

- **Missing parentheses around macro parameters and the whole expansion**, which silently changes meaning through operator precedence (see `BAD_SQUARE` above).
- **Passing expressions with side effects to macros**, e.g. `MAX(i++, j)` — since the macro text-substitutes its argument, `i++` may be evaluated more than once, incrementing `i` an unexpected number of times.
- **Multi-statement macros without `do { } while(0)`**, which can silently attach only the first statement to an enclosing `if` and leave the rest running unconditionally.
- **Confusing macros with functions.** Macros have no type checking on their arguments and no scope — a bug in a macro can be much harder to debug than a bug in a function because the compiler error points at the *expanded* code, not your original line.

## Exercises

1. **`ex1.c`** — Define object-like macros for a rectangle's `WIDTH` and `HEIGHT`, and a function-like macro `AREA(w, h)` (with correct parentheses). Print the rectangle's area using the macro.
2. **`ex2.c`** — Define a function-like macro `IS_EVEN(n)` that expands to a boolean expression, and use `#ifdef`/`#else`/`#endif` to compile a different greeting message depending on whether a `VERBOSE` macro is defined (try compiling once with `-DVERBOSE` and once without).

### Mini-project

There is no mini-project for Day 22.

## How to compile & run

```bash
gcc exercises/ex1.c -o ex1 && ./ex1
gcc exercises/ex2.c -o ex2 && ./ex2

# try the conditional-compilation branch in ex2:
gcc -DVERBOSE exercises/ex2.c -o ex2_verbose && ./ex2_verbose
```
