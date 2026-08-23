# Day 27: Searching algorithms

Sorting and searching go hand in hand — yesterday you built the ability to order data; today you'll learn how to find things in it efficiently. Linear search always works but doesn't scale; binary search is dramatically faster but demands sorted input and careful bound handling. You'll also implement a hash-table-backed search to see O(1) average lookup in action, tying together arrays, structs, and the mod/hash function ideas from earlier days.

## Learning objectives

- Implement linear search and explain why it's O(n) regardless of data order
- Implement binary search correctly, including the classic off-by-one traps
- Compare binary search's O(log n) behavior against linear search's O(n) with a real comparison count
- Understand what a hash table trades off to get average O(1) lookup, and implement a minimal one with chaining
- Choose the right search strategy based on whether data is sorted, how often it changes, and how it will be queried

## Concepts

### Linear search

Check every element until you find a match or run out of array. No ordering requirement, works on any data.

```c
#include <stdbool.h>

int linear_search(const int arr[], int n, int target) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == target) {
            return i; // found at index i
        }
    }
    return -1; // not found
}
```

Worst case O(n) — the target might be last, or absent. This is the only option for unsorted data, and for small arrays it's often faster in practice than a fancier algorithm because of its simplicity and cache-friendly sequential access.

### Binary search

If the array is sorted, you can repeatedly cut the search space in half by comparing the target to the middle element.

```c
int binary_search(const int arr[], int n, int target) {
    int low = 0;
    int high = n - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2; // avoids overflow vs. (low + high) / 2
        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1; // not found
}
```

Worst case O(log n) — every comparison eliminates half the remaining elements. The array **must** be sorted first; running binary search on unsorted data gives meaningless results without any warning. Note `mid = low + (high - low) / 2` instead of `(low + high) / 2` — the latter can overflow `int` for very large arrays since `low + high` might exceed `INT_MAX` even when both individually fit.

A recursive version reads naturally, connecting back to Day 25:

```c
int binary_search_rec(const int arr[], int low, int high, int target) {
    if (low > high) {
        return -1; // base case: search space exhausted
    }
    int mid = low + (high - low) / 2;
    if (arr[mid] == target) {
        return mid;
    } else if (arr[mid] < target) {
        return binary_search_rec(arr, mid + 1, high, target);
    } else {
        return binary_search_rec(arr, low, mid - 1, target);
    }
}
```

### Counting comparisons: why the difference matters

For an array of 1,000,000 sorted integers, linear search might need up to 1,000,000 comparisons; binary search needs at most ~20 (since 2^20 > 1,000,000). That gap only widens as data grows — it's the difference between a search that's instant and one that's noticeably slow.

### Hash tables: trading space for O(1) average lookup

A hash table maps keys to array indices via a hash function, giving average O(1) insert/search/delete. Collisions (two keys hashing to the same index) are commonly handled with **chaining** — each bucket holds a linked list of entries.

```c
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 101 // prime size reduces clustering

typedef struct Node {
    char *key;
    int value;
    struct Node *next;
} Node;

Node *table[TABLE_SIZE];

unsigned int hash(const char *key) {
    unsigned int h = 5381;
    while (*key) {
        h = h * 33 + (unsigned char)(*key++); // djb2-style hash
    }
    return h % TABLE_SIZE;
}

void table_insert(const char *key, int value) {
    unsigned int idx = hash(key);
    Node *node = malloc(sizeof(Node));
    node->key = malloc(strlen(key) + 1);
    strcpy(node->key, key); // strdup() is POSIX, not standard C -- do it by hand
    node->value = value;
    node->next = table[idx]; // insert at head of the bucket's chain
    table[idx] = node;
}

int table_search(const char *key, int *out_value) {
    unsigned int idx = hash(key);
    for (Node *cur = table[idx]; cur != NULL; cur = cur->next) {
        if (strcmp(cur->key, key) == 0) {
            *out_value = cur->value;
            return 1; // found
        }
    }
    return 0; // not found
}
```

Average case O(1) assuming a decent hash function spreads keys evenly and the load factor (entries / buckets) stays reasonable. Worst case (all keys collide into one bucket) degrades to O(n) — the chain becomes a linear search. This is exactly the tradeoff: hash tables give up ordering and worst-case guarantees in exchange for excellent average performance.

## Common pitfalls

- **Running binary search on unsorted data.** It won't crash — it'll just silently return wrong answers or false negatives, which is worse than crashing because it looks like it worked.
- **Off-by-one errors in binary search bounds.** Using `<` instead of `<=` in the while condition, or `mid` instead of `mid + 1`/`mid - 1` when narrowing, causes infinite loops or missed elements. Test with arrays of size 0, 1, and 2, and with the target at both ends.
- **Integer overflow computing the midpoint.** `(low + high) / 2` can overflow for large arrays; prefer `low + (high - low) / 2`.
- **Forgetting to free chained hash table entries** (and their duplicated key strings) when tearing down the table — each `malloc` needs a matching `free`.

## Exercises

1. **`ex1.c`** — Implement `int linear_search(const int arr[], int n, int target)` and `int binary_search(const int arr[], int n, int target)`. In `main()`, run both against the same sorted test array for a value that exists and one that doesn't, printing the index found (or -1) and a comparison count for each.
2. **`ex2.c`** — Build a small hash table with chaining that maps `const char *` keys to `int` values (`hash`, `table_insert`, `table_search`). Insert at least 6 key-value pairs, look up a few (including one missing key), and free every allocated node and key before the program exits.

## How to compile & run

```bash
gcc exercises/ex1.c -o ex1 && ./ex1
gcc exercises/ex2.c -o ex2 && ./ex2
```
