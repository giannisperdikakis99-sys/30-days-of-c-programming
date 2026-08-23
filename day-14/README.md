# Day 14: Pointers basics

Pointers are the feature that makes C both powerful and infamous. Every variable you've written so far lives at some address in memory, and a pointer is simply a variable that stores that address instead of storing a value directly. Understanding pointers unlocks efficient array/string handling, dynamic memory, and the "pass by reference" style you'll need starting tomorrow — so today we slow down and build the mental model carefully, one step at a time.

## Learning objectives

- Explain what a memory address is and how a pointer variable stores one
- Declare pointers correctly and use `&` (address-of) and `*` (dereference) confidently
- Trace, by hand, what happens in memory when a pointer is assigned, dereferenced, or reassigned
- Understand `NULL` pointers and why dereferencing one is dangerous
- Recognize the difference between the pointer itself and the thing it points to

## Concepts

### Every variable has an address

When you declare `int score = 90;`, the computer reserves a few bytes of memory somewhere and calls that spot `score`. You can ask C for the *address* of that spot using the `&` operator.

```c
#include <stdio.h>

int main(void) {
    int score = 90;
    printf("value of score:   %d\n", score);
    printf("address of score: %p\n", (void *)&score);
    return 0;
}
```

Run this and you'll see something like `address of score: 0x7ffee2a1c9ac` — an actual memory location. That address will differ every time you run the program, and that's fine; what matters is that it's a real, unique location where `score`'s bytes live.

### A pointer is a variable that stores an address

A pointer variable's *value* is an address. You declare one with a `*` in the type, and its type must match the type of thing it points to (an `int *` points to an `int`, a `char *` points to a `char`, and so on).

```c
#include <stdio.h>

int main(void) {
    int score = 90;
    int *scorePtr = &score;   // scorePtr now holds the address of score

    printf("score:           %d\n", score);
    printf("&score:          %p\n", (void *)&score);
    printf("scorePtr:        %p\n", (void *)scorePtr);   // same address as &score
    printf("*scorePtr:       %d\n", *scorePtr);          // dereference: "the value at that address"
    return 0;
}
```

Think of it like this:

```
Memory:
  address 0x1000  ->  [ 90 ]   <- this box is named `score`
  address 0x2000  ->  [ 0x1000 ]  <- this box is named `scorePtr`, and it stores the address 0x1000
```

`scorePtr` doesn't contain `90` — it contains the *address where 90 lives*. To get back to the `90`, you "dereference" the pointer with `*scorePtr`, which means "go to the address stored in scorePtr, and give me the value there."

### Tracing an assignment through a pointer

This is the step that trips people up most, so let's trace it line by line:

```c
#include <stdio.h>

int main(void) {
    int score = 90;
    int *scorePtr = &score;

    printf("before: score = %d\n", score);   // 90

    *scorePtr = 100;   // "go to the address in scorePtr, and put 100 there"

    printf("after:  score = %d\n", score);   // 100 -- score itself changed!
    return 0;
}
```

Step by step:
1. `score` is created; it holds `90` at, say, address `0x1000`.
2. `scorePtr` is created; it holds the value `0x1000` (the address of `score`).
3. `*scorePtr = 100` does NOT change `scorePtr`'s own value (it still holds `0x1000`). Instead it reaches through the pointer to the address it holds, and overwrites what's stored *there* with `100`.
4. Since `0x1000` is where `score` lives, `score` is now `100` — even though we never wrote `score = 100` directly.

This is the whole idea behind pointers: they let one piece of code change a variable that "belongs" to another part of the program, as long as it has that variable's address.

### `*` means two different things — don't confuse them

- In a **declaration**, `int *p;` means "p is a pointer to an int." The `*` here is part of the type.
- In an **expression**, `*p` means "dereference p" — go get the value at the address p holds.

```c
int  x = 5;
int *p = &x;   // declaration: p is a pointer to int, initialized to &x
*p = 10;       // expression: dereference p, assign 10 to what it points to
```

### NULL pointers

A pointer that isn't pointing anywhere valid should be set to `NULL` (defined in `<stddef.h>`, and also available via `<stdio.h>`). Dereferencing a `NULL` (or otherwise uninitialized) pointer is undefined behavior and typically crashes your program — always check before you dereference a pointer that might not have been set.

```c
#include <stdio.h>
#include <stddef.h>

int main(void) {
    int *p = NULL;

    if (p == NULL) {
        printf("p is not pointing at anything yet\n");
    } else {
        printf("*p = %d\n", *p);
    }
    return 0;
}
```

### Pointers to pointers to different variables

A pointer can be reassigned to point somewhere else entirely — this changes which variable it refers to, not the value of either variable.

```c
#include <stdio.h>

int main(void) {
    int a = 1;
    int b = 2;
    int *p = &a;

    printf("*p = %d (pointing at a)\n", *p); // 1

    p = &b; // now p points at b instead
    printf("*p = %d (pointing at b)\n", *p); // 2

    *p = 99; // this changes b, not a
    printf("a = %d, b = %d\n", a, b); // a = 1, b = 99
    return 0;
}
```

### sizeof a pointer

A pointer's size doesn't depend on what it points to — on most modern systems it's 8 bytes (64-bit address), whether it's an `int *` or a `char *`. Don't confuse `sizeof(p)` (size of the pointer variable itself) with `sizeof(*p)` (size of the thing it points to).

```c
#include <stdio.h>

int main(void) {
    int x = 5;
    int *p = &x;
    printf("sizeof(p)  = %zu\n", sizeof(p));   // size of the pointer, e.g. 8
    printf("sizeof(*p) = %zu\n", sizeof(*p));  // size of an int, e.g. 4
    return 0;
}
```

## Common pitfalls

- **Dereferencing an uninitialized or NULL pointer** — always initialize pointers (even if just to `NULL`) and check before dereferencing.
- **Confusing `&` and `*`** — `&` gets an address from a variable, `*` gets a value from an address. They are opposites.
- **Thinking a pointer "is" the variable it points to** — a pointer is its own variable with its own address; it just happens to store another variable's address as its value.
- **Returning the address of a local variable from a function** — once the function returns, that local variable no longer exists, and the pointer becomes invalid (a "dangling pointer"). You'll see safe patterns for this on Day 16.

## Exercises

1. **ex1.c** — Declare an `int` variable and a pointer to it. Print the variable's value, its address, the pointer's value, and the dereferenced pointer, then use the pointer to change the variable's value and print it again.
2. **ex2.c** — Declare two `int` variables and one pointer. Point the pointer at the first variable, print through it, then repoint it at the second variable and print through it again, showing that the same pointer can refer to different variables over time.

## How to compile & run

```bash
gcc -Wall -Wextra -std=c99 exercises/ex1.c -o ex1 && ./ex1
gcc -Wall -Wextra -std=c99 exercises/ex2.c -o ex2 && ./ex2
```
