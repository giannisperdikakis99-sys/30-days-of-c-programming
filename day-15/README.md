# Day 15: Pointers & arrays

In C, arrays and pointers are close cousins: the name of an array can decay into a pointer to its first element, and you can walk through an array using pointer arithmetic instead of index brackets. Understanding this relationship demystifies a lot of C code you'll see in the wild (including string handling from Day 13) and gives you a second, often faster, way to think about iterating over data.

## Learning objectives

- Understand array-to-pointer decay: how an array name behaves like a pointer to its first element
- Perform pointer arithmetic (`ptr + 1`, `ptr++`) and know that it moves by `sizeof(element)` bytes, not one byte
- Rewrite array-indexing loops using pointer arithmetic and vice versa
- Pass arrays to functions and understand why the function only receives a pointer, not the whole array
- Apply pointer arithmetic to solve a real problem: checking whether a string is a palindrome

## Concepts

### An array name decays to a pointer

When you use an array's name in most expressions, it "decays" into a pointer to its first element. This is why `arr` and `&arr[0]` print the same address.

```c
#include <stdio.h>

int main(void) {
    int nums[5] = {10, 20, 30, 40, 50};

    printf("nums:      %p\n", (void *)nums);
    printf("&nums[0]:  %p\n", (void *)&nums[0]);
    printf("*nums:     %d\n", *nums); // same as nums[0]

    return 0;
}
```

### Pointer arithmetic moves by element size

Adding `1` to a pointer doesn't move it forward by one byte — it moves forward by `sizeof` one element of the type it points to. This is what makes `ptr + i` line up exactly with `arr[i]`.

```c
#include <stdio.h>

int main(void) {
    int nums[5] = {10, 20, 30, 40, 50};
    int *p = nums; // decays to &nums[0]

    for (int i = 0; i < 5; i++) {
        printf("nums[%d] = %d, *(p+%d) = %d, address = %p\n",
               i, nums[i], i, *(p + i), (void *)(p + i));
    }
    return 0;
}
```

Notice the addresses increase by `4` each step (the size of `int` on most systems) — that's pointer arithmetic doing the scaling for you.

### Walking an array with a moving pointer

Instead of indexing, you can advance the pointer itself:

```c
#include <stdio.h>

int main(void) {
    int nums[5] = {10, 20, 30, 40, 50};
    int *p = nums;

    for (int i = 0; i < 5; i++) {
        printf("%d ", *p); // dereference current position
        p++;               // move to the next element
    }
    printf("\n");
    return 0;
}
```

`arr[i]` and `*(arr + i)` mean exactly the same thing in C — array indexing is, under the hood, pointer arithmetic. That's also why `p[i]` works even when `p` is a plain pointer, not an array.

### Arrays as function parameters

When you pass an array to a function, C only passes a pointer to its first element — the function has no idea how many elements there originally were. That's why array-processing functions almost always take a separate `size` (or `length`) parameter, and why `sizeof` on a parameter that "looks like" an array actually returns the size of a pointer, not the array.

```c
#include <stdio.h>

void printArray(int *arr, int size) {
    // Inside here, sizeof(arr) would be the size of a pointer (e.g. 8),
    // NOT the size of the original array -- that's why `size` is required.
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main(void) {
    int nums[5] = {1, 2, 3, 4, 5};
    printArray(nums, 5); // nums decays to a pointer here
    return 0;
}
```

### Pointer arithmetic on strings

Since a C string is a `char` array, everything above applies to strings too. This lets you write compact string-processing code with two pointers marching toward each other, which is exactly the technique the mini-project uses.

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char word[] = "hello";
    char *start = word;
    char *end = word + strlen(word) - 1; // points at the last character

    while (start < end) {
        printf("comparing '%c' and '%c'\n", *start, *end);
        start++;
        end--;
    }
    return 0;
}
```

### Pointer comparison and NULL-terminated traversal

You can also walk a string by advancing a pointer until it hits the terminator, without ever computing `strlen` up front:

```c
#include <stdio.h>

int countChars(const char *s) {
    int count = 0;
    while (*s != '\0') {
        count++;
        s++;
    }
    return count;
}

int main(void) {
    printf("%d\n", countChars("pointers")); // 8
    return 0;
}
```

## Common pitfalls

- **Walking a pointer off the end of an array** — pointer arithmetic doesn't check bounds for you; going past the last valid element (and dereferencing) is undefined behavior.
- **Assuming `sizeof` works on a function parameter the way it does on the original array** — inside a function, an "array parameter" is really just a pointer, so `sizeof` gives you the pointer's size, not the array's.
- **Mixing up `char *word = "hi";` (a pointer to a string literal, which is read-only) with `char word[] = "hi";` (a modifiable copy)** — trying to modify a string literal through a `char *` is undefined behavior.
- **Forgetting that two pointers into different arrays are not meaningfully comparable** — pointer comparison (`<`, `>`) is only well-defined for pointers into the same array.

## Exercises

1. **ex1.c** — Given an `int` array, print all of its elements twice: once using index notation (`arr[i]`) and once using pointer arithmetic (`*(ptr + i)`), confirming they produce the same output.
2. **ex2.c** — Write a function `int sumArray(int *arr, int size)` that returns the sum of the array's elements by walking a pointer through it (using `*ptr` and `ptr++`, not `arr[i]`), and call it from `main`.
3. **mini_project.c** — Write a palindrome checker: read a word from the user and use two pointers (one starting at the front, one at the back) that move toward each other, comparing characters, to determine whether the word reads the same forwards and backwards.

## How to compile & run

```bash
gcc -Wall -Wextra -std=c99 exercises/ex1.c -o ex1 && ./ex1
gcc -Wall -Wextra -std=c99 exercises/ex2.c -o ex2 && ./ex2
gcc -Wall -Wextra -std=c99 exercises/mini_project.c -o palindrome && ./palindrome
```
