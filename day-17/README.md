# Day 17: Dynamic memory (malloc/free)

Every array you've written so far has had a fixed size decided at compile time. But real programs often don't know how much data they'll need to store until the program is running — how many students are in a class, how many words are in a file. Dynamic memory allocation lets you request exactly the memory you need, when you need it, from a region called the **heap**, and you are responsible for giving it back when you're done.

## Learning objectives

- Understand the difference between stack memory (local variables) and heap memory (dynamically allocated)
- Allocate memory at runtime with `malloc` and `calloc`, and always check the result
- Resize a dynamic allocation with `realloc`
- Release memory with `free` and understand why forgetting to do so causes a memory leak
- Recognize dangling pointers and double-free bugs, and know how to avoid them

## Concepts

### Stack vs. heap, briefly

Local variables (like `int x;` inside a function) live on the **stack**, and are automatically cleaned up when the function returns. Memory you request with `malloc` lives on the **heap**, and stays allocated until you explicitly `free` it — even after the function that allocated it returns. This is what makes dynamic memory useful: it can outlive the function call that created it, and its size can be decided at runtime.

### Allocating memory with malloc

`malloc(size)` requests `size` bytes from the heap and returns a `void *` pointing to the start of that block, or `NULL` if the allocation failed. You must include `<stdlib.h>` and always check for `NULL` before using the result.

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n = 5;
    int *arr = malloc(n * sizeof(int)); // room for 5 ints

    if (arr == NULL) {
        fprintf(stderr, "allocation failed\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        arr[i] = i * i; // arr behaves just like a normal array
    }

    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(arr); // give the memory back when done
    arr = NULL; // avoid leaving a dangling pointer around
    return 0;
}
```

Note `n * sizeof(int)` — `malloc` doesn't know what type you're storing, only how many bytes you want, so you compute the byte count yourself. Using `sizeof(int)` (rather than hardcoding `4`) keeps the code portable.

### calloc: allocate and zero-initialize

`calloc(count, size)` is like `malloc` but takes the element count and element size separately, and it zero-initializes the memory for you — useful when you want to be sure there's no leftover garbage data.

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n = 5;
    int *arr = calloc(n, sizeof(int)); // 5 ints, all set to 0

    if (arr == NULL) {
        fprintf(stderr, "allocation failed\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]); // prints 0 0 0 0 0
    }
    printf("\n");

    free(arr);
    return 0;
}
```

### Resizing with realloc

If you don't know the final size up front, `realloc` lets you grow (or shrink) an existing allocation. It may move the block to a new address, so always reassign the result — and never lose the original pointer if `realloc` fails.

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int capacity = 2;
    int *arr = malloc(capacity * sizeof(int));
    if (arr == NULL) return 1;

    arr[0] = 10;
    arr[1] = 20;

    // need more room -- grow to 4 elements
    capacity = 4;
    int *bigger = realloc(arr, capacity * sizeof(int));
    if (bigger == NULL) {
        free(arr); // realloc failed; original block is still valid, so free it
        return 1;
    }
    arr = bigger; // safe to reassign now that we know it succeeded

    arr[2] = 30;
    arr[3] = 40;

    for (int i = 0; i < capacity; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(arr);
    return 0;
}
```

### Freeing memory and avoiding leaks

Every successful `malloc`/`calloc`/`realloc` must eventually be matched with exactly one `free`. If you lose the pointer to a block before freeing it, that memory is leaked — the program can no longer reach it, but the operating system won't reclaim it until the program exits.

```c
#include <stdio.h>
#include <stdlib.h>

void leaky(void) {
    int *data = malloc(10 * sizeof(int));
    // ... use data ...
    // BUG: no free(data) here -- this memory leaks every time leaky() is called
}

void correct(void) {
    int *data = malloc(10 * sizeof(int));
    if (data == NULL) return;
    // ... use data ...
    free(data); // matched allocation/free
}

int main(void) {
    correct();
    return 0;
}
```

### Dangling pointers and double frees

After you `free` a pointer, the memory it pointed to is no longer yours — using it again (reading, writing, or freeing it a second time) is undefined behavior. A simple habit that prevents a lot of bugs: set a pointer to `NULL` immediately after freeing it, since `free(NULL)` is always safe and does nothing.

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int *p = malloc(sizeof(int));
    if (p == NULL) return 1;

    *p = 42;
    free(p);
    p = NULL; // now p is safely "empty" instead of dangling

    // free(p);      // would be a no-op now, thanks to setting p = NULL
    // printf("%d\n", *p); // this would be undefined behavior if we tried it
    return 0;
}
```

## Common pitfalls

- **Not checking `malloc`/`calloc`/`realloc` for `NULL`** — allocation can fail (especially for large requests), and dereferencing a `NULL` pointer crashes your program.
- **Forgetting to `free` allocated memory** — every heap allocation needs a matching `free`; losing track of a pointer before freeing it causes a memory leak.
- **Using a pointer after `free`ing it (use-after-free) or calling `free` twice on the same pointer (double free)** — both are undefined behavior; set pointers to `NULL` after freeing to make accidental reuse obvious.
- **Assigning `realloc`'s result directly back to the original pointer** (`arr = realloc(arr, ...)`) — if `realloc` fails and returns `NULL`, you overwrite your only reference to the original block, leaking it. Assign to a temporary pointer first, check it, then update `arr`.

## Exercises

1. **ex1.c** — Ask the user how many integers they want to enter, `malloc` an array of that size, read the numbers into it, print their sum, and free the array.
2. **ex2.c** — Start with a small dynamically allocated array (capacity 2), then use `realloc` to grow it as you add more elements (at least 5), printing the final array and freeing it at the end.
3. **mini_project.c** — not applicable for Day 17.

## How to compile & run

```bash
gcc -Wall -Wextra -std=c99 exercises/ex1.c -o ex1 && ./ex1
gcc -Wall -Wextra -std=c99 exercises/ex2.c -o ex2 && ./ex2
```
