# Day 11: Arrays (1D)

Every variable you've used so far holds exactly one value. But most real data comes in collections — a list of exam scores, a week of temperatures, a set of usernames. Arrays let you store many values of the same type under one name and access any of them instantly by position (index), which is the foundation for almost everything you'll build from here on.

## Learning objectives

- Declare, initialize, and index a 1D array
- Understand that array indices start at 0 and that C does not bounds-check them
- Loop over an array to read, process, and modify its elements
- Pass an array to a function and understand why the size must be passed separately
- Use arrays to solve common problems: finding a max/min, computing a sum/average, searching for a value

## Concepts

### Declaring and initializing arrays

```c
#include <stdio.h>

int main(void) {
    int scores[5];             // an array of 5 ints, uninitialized (garbage values)
    int primes[5] = {2, 3, 5, 7, 11}; // initialized with explicit values
    int zeros[5] = {0};        // first element 0, rest are zero-initialized too

    printf("%d\n", primes[0]); // 2 -- first element, index 0
    printf("%d\n", primes[4]); // 11 -- last element, index size-1

    scores[0] = 90;            // assign into an array slot like a normal variable
    printf("%d\n", scores[0]);

    return 0;
}
```

The number in `int scores[5]` is the array's fixed **size** — once declared, a plain C array cannot grow or shrink. Indices run from `0` to `size - 1`; there is no index `5` in a 5-element array.

### Looping over an array

The `for` loop from Day 08 is the natural tool for visiting every element.

```c
#include <stdio.h>

int main(void) {
    int scores[5] = {90, 85, 78, 92, 88};

    for (int i = 0; i < 5; i++) {
        printf("scores[%d] = %d\n", i, scores[i]);
    }

    int sum = 0;
    for (int i = 0; i < 5; i++) {
        sum += scores[i];
    }
    printf("Average: %.2f\n", sum / 5.0);

    return 0;
}
```

Using `sizeof(scores) / sizeof(scores[0])` instead of hard-coding `5` is a common technique to compute an array's length automatically — but it only works where the array itself is visible (it stops working once the array has decayed to a pointer, e.g. inside a function that received it as a parameter).

```c
int len = sizeof(scores) / sizeof(scores[0]); // 5
```

### Out-of-bounds access is undefined behavior

C does **not** check that an index is valid. Reading or writing `scores[5]` or `scores[-1]` on a 5-element array compiles and may even appear to "work" sometimes — but it's reading or corrupting memory that doesn't belong to the array, and the behavior is unpredictable. Always keep indices within `0` to `size - 1`.

```c
int arr[3] = {1, 2, 3};
// arr[3] = 99;  // BUG: out of bounds, undefined behavior — do not do this
```

### Passing arrays to functions

When you pass an array to a function, C passes a pointer to its first element — not a copy of the whole array. This means the function can modify the caller's array directly, and it means the function has no way to know the array's size on its own, so you must pass the size as a separate parameter.

```c
#include <stdio.h>

double average(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return (double)sum / size;
}

void doubleAll(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] *= 2; // this DOES change the caller's array
    }
}

int main(void) {
    int nums[4] = {1, 2, 3, 4};

    printf("Average: %.2f\n", average(nums, 4));

    doubleAll(nums, 4);
    for (int i = 0; i < 4; i++) {
        printf("%d ", nums[i]); // 2 4 6 8
    }
    printf("\n");

    return 0;
}
```

Note the contrast with Day 09: plain variables are passed by value (function gets a copy), but arrays behave differently — the function operates on the original data.

### Searching for a value

```c
#include <stdio.h>

int findIndex(int arr[], int size, int target) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            return i; // found it
        }
    }
    return -1; // not found
}

int main(void) {
    int nums[5] = {4, 8, 15, 16, 23};
    int index = findIndex(nums, 5, 16);

    if (index != -1) {
        printf("Found at index %d\n", index);
    } else {
        printf("Not found\n");
    }

    return 0;
}
```

## Common pitfalls

- **Off-by-one errors**: looping with `i <= size` instead of `i < size`, which reads or writes one past the end of the array.
- **Forgetting that array indices start at 0**, so the last valid index is `size - 1`, not `size`.
- **Forgetting to pass the size to a function that takes an array** — the function cannot infer it from the array parameter alone.
- **Using `sizeof(arr) / sizeof(arr[0])` inside a function that received the array as a parameter** — inside the function, `arr` is really a pointer, so `sizeof(arr)` gives the pointer's size, not the array's.

## Exercises

1. **ex1.c** — Read `N` integers from the user into an array (assume `N <= 100`), then write a function `int findMax(int arr[], int size)` that returns the largest value, and print it.
2. **ex2.c** — Read `N` integers into an array, then write a function `void reverseArray(int arr[], int size)` that reverses the array in place (modifies the caller's array), and print the array before and after reversing.

## How to compile & run

```bash
gcc exercises/ex1.c -o ex1 && ./ex1
gcc exercises/ex2.c -o ex2 && ./ex2
```
