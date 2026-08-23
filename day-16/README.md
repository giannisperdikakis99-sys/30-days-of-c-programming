# Day 16: Pointers & functions (pass by reference)

So far, every function you've written receives *copies* of its arguments — changes inside the function stay inside the function. That's fine for computing a result, but what if you need a function to modify a variable that belongs to the caller, or to return more than one value? The answer is to pass a pointer to the variable instead of the variable itself, a technique commonly called "pass by reference" in C (even though, technically, C only ever passes by value — it's the address itself that gets copied).

## Learning objectives

- Explain why C functions can't modify the caller's variables unless given a pointer
- Write functions that take pointer parameters and modify the caller's data through them
- Use pass-by-reference to return multiple values from a single function
- Apply `const` to pointer parameters that should only read data, not modify it
- Recognize when to pass by value vs. by pointer

## Concepts

### Pass by value: the default, and its limitation

Normally, when you pass an argument to a function, C copies its value into the function's parameter. Modifying the parameter inside the function has no effect on the caller's original variable.

```c
#include <stdio.h>

void tryToDouble(int n) {
    n = n * 2; // only changes the local copy
}

int main(void) {
    int x = 5;
    tryToDouble(x);
    printf("x = %d\n", x); // still 5 -- tryToDouble never touched the real x
    return 0;
}
```

### Pass by reference: give the function an address

If instead we pass the *address* of `x`, the function can dereference that address to reach the original variable and change it.

```c
#include <stdio.h>

void doubleIt(int *n) {
    *n = *n * 2; // dereference: modify whatever n points to
}

int main(void) {
    int x = 5;
    doubleIt(&x);          // pass the address of x
    printf("x = %d\n", x); // 10 -- the real x changed
    return 0;
}
```

Here's the key mental model: `doubleIt` receives a copy of the *address* of `x`, not a copy of `x` itself. Following that address (`*n`) leads straight back to `x`'s own memory, so writing through it really does change `x`.

### The classic example: swap

A textbook demonstration of why pass-by-reference matters is a `swap` function. It's impossible to write a working swap using plain `int` parameters — you need pointers.

```c
#include <stdio.h>

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main(void) {
    int x = 1, y = 2;
    printf("before: x=%d y=%d\n", x, y);
    swap(&x, &y);
    printf("after:  x=%d y=%d\n", x, y);
    return 0;
}
```

### Returning multiple values

A C function can only `return` one value directly, but by writing results through pointer parameters, a function can hand back as many values as it needs.

```c
#include <stdio.h>

void minMax(int *arr, int size, int *min, int *max) {
    *min = arr[0];
    *max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] < *min) *min = arr[i];
        if (arr[i] > *max) *max = arr[i];
    }
}

int main(void) {
    int nums[] = {4, 8, 1, 9, 3};
    int smallest, largest;

    minMax(nums, 5, &smallest, &largest);
    printf("min = %d, max = %d\n", smallest, largest);
    return 0;
}
```

### const with pointer parameters

If a function only needs to *read* through a pointer and should never modify what it points to, mark the parameter `const`. This documents intent and lets the compiler catch accidental writes.

```c
#include <stdio.h>

void printValue(const int *n) {
    printf("value: %d\n", *n);
    // *n = 5;  // would be a compile error -- good, that's the point
}

int main(void) {
    int x = 42;
    printValue(&x);
    return 0;
}
```

### When to use a pointer parameter vs. plain pass-by-value

- Use plain pass-by-value when the function only needs to *read* a small piece of data (like an `int` or a `double`) and doesn't need to modify the caller's copy.
- Use a pointer parameter when the function needs to **modify** the caller's variable, or needs to return **more than one** result, or is working with something too large to copy efficiently (like a big struct, covered on Day 18).
- Arrays are already passed as pointers by default (Day 15), so functions that modify array contents don't need any extra syntax — they just index or dereference the pointer they were given.

## Common pitfalls

- **Forgetting `&` at the call site** — calling `doubleIt(x)` instead of `doubleIt(&x)` when the parameter is `int *` is a type mismatch the compiler should flag; always pass the address explicitly.
- **Forgetting `*` inside the function** — writing `n = n * 2` when `n` is `int *` reassigns the local pointer copy, not the caller's variable; you need `*n = *n * 2`.
- **Dereferencing a pointer parameter that was passed as `NULL`** — if a pointer argument is optional, check it against `NULL` before dereferencing.
- **Returning the address of a local variable** — a function must never `return &localVar;` for a variable declared inside it; that memory is no longer valid once the function returns. Pointer parameters supplied by the caller don't have this problem because the caller's variable outlives the call.

## Exercises

1. **ex1.c** — Write a function `void increment(int *n)` that adds 1 to whatever `n` points to. Call it on a variable in `main` and print the value before and after.
2. **ex2.c** — Write a function `void swap(int *a, int *b)` that swaps the values of two integers, then use it in `main` to swap two variables and print them before and after.
3. **mini_project.c** — not applicable for Day 16.

## How to compile & run

```bash
gcc -Wall -Wextra -std=c99 exercises/ex1.c -o ex1 && ./ex1
gcc -Wall -Wextra -std=c99 exercises/ex2.c -o ex2 && ./ex2
```
