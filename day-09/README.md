# Day 09: Functions basics

Every program you've written so far lives entirely inside `main`. That works for small examples, but real programs quickly become long, repetitive, and hard to follow if everything is crammed into one place. Functions let you name a piece of logic, write it once, and reuse it — they're the single biggest tool for keeping C code organized and readable.

## Learning objectives

- Define a function with a return type, name, and parameter list
- Declare a function prototype and explain why it's needed before `main`
- Call a function and use its return value
- Understand parameter passing by value (what changes inside a function stays inside it, for now)
- Understand variable scope: local vs. global

## Concepts

### Why functions?

Without functions, doing the same calculation twice means copy-pasting code. With a function, you write the logic once and call it as many times as you like.

```c
#include <stdio.h>

int square(int n) {
    return n * n;
}

int main(void) {
    printf("%d\n", square(3));
    printf("%d\n", square(7));
    return 0;
}
```

### Anatomy of a function

A function definition has four parts: a **return type** (what kind of value it hands back, or `void` if nothing), a **name**, a **parameter list** (the inputs it accepts, or `void` if none), and a **body** in braces.

```c
int add(int a, int b) {   // return type: int, name: add, params: a, b
    int result = a + b;   // body
    return result;        // return type must match what we return
}
```

A function that doesn't return anything uses `void` as its return type, and simply omits `return` (or uses a bare `return;` to exit early).

```c
void greet(const char *name) {
    printf("Hello, %s!\n", name);
}
```

### Function prototypes

C reads your file top to bottom. If `main` calls a function that's defined *below* it, the compiler hasn't seen that function yet and will complain (or, in older C, assume a dangerous default). The fix is a **prototype**: a one-line declaration near the top of the file that tells the compiler the function's signature in advance.

```c
#include <stdio.h>

int square(int n); // prototype — promises this function exists

int main(void) {
    printf("%d\n", square(5));
    return 0;
}

int square(int n) { // actual definition, can come after main
    return n * n;
}
```

Alternatively, you can just define the function above `main` entirely, which avoids needing a separate prototype — both styles are common; this tutorial will use whichever is clearer for the example.

### Parameters are passed by value

When you call a function, C copies the arguments into the function's parameters. Changes made to a parameter inside the function do **not** affect the caller's original variable — you're working on a copy.

```c
#include <stdio.h>

void tryToDouble(int x) {
    x = x * 2; // only changes the local copy
}

int main(void) {
    int value = 10;
    tryToDouble(value);
    printf("%d\n", value); // still 10!
    return 0;
}
```

We'll see how to actually modify the caller's variable using pointers later in this tutorial (Day 16). For now, just remember: plain parameters are one-way, in only.

### Scope: local vs. global

Variables declared inside a function (including its parameters) are **local** — they exist only while that function is running and are invisible outside it. Variables declared outside any function are **global** and visible everywhere in the file after their declaration. Prefer local variables and function parameters/return values for passing data around; reach for globals sparingly, since they make code harder to reason about.

```c
#include <stdio.h>

int counter = 0; // global: visible to every function below

void increment(void) {
    counter++; // modifies the global directly
}

int main(void) {
    increment();
    increment();
    printf("%d\n", counter); // 2
    return 0;
}
```

## Common pitfalls

- **Forgetting a prototype** when a function is defined after `main`, leading to compiler errors or warnings about an "implicit declaration."
- **Mismatched return type**, e.g. declaring `void` but trying to `return someValue;`, or declaring `int` and forgetting to `return` anything on some code path.
- **Assuming a function can modify its caller's variables** through plain (non-pointer) parameters — it can't; each call gets its own copy.
- **Shadowing**: naming a local variable or parameter the same as a global, which silently hides the global inside that function.

## Exercises

1. **ex1.c** — Write a function `int isEven(int n)` that returns 1 if `n` is even and 0 otherwise, then call it from `main` to check several numbers entered by the user.
2. **ex2.c** — Write a function `void printSeparator(char symbol, int length)` that prints a line made of `length` copies of `symbol`, then use it to print a small formatted report (e.g. a title, a separator line, then a footer).

## How to compile & run

```bash
gcc exercises/ex1.c -o ex1 && ./ex1
gcc exercises/ex2.c -o ex2 && ./ex2
```
