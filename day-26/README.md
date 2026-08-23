# Day 26: Sorting algorithms

Sorting is one of the most-studied problems in computer science, and implementing a few sorts by hand is the fastest way to internalize how algorithmic complexity actually plays out in real code. Today you'll implement three classic O(n^2) sorts — bubble, selection, and insertion — understand why they're simple but slow, and get an intuition for the divide-and-conquer sorts (merge sort, quicksort) that do better. The mini-project turns this into something visual: a console sorting visualizer that prints the array's state at every step.

## Learning objectives

- Implement bubble sort, selection sort, and insertion sort from memory
- Trace comparisons and swaps by hand and count them to reason about time complexity
- Explain why bubble/selection/insertion sort are all O(n^2) in the worst case, and when insertion sort is actually a good practical choice
- Understand the divide-and-conquer idea behind merge sort and implement it
- Distinguish stable vs. unstable sorts and in-place vs. not-in-place sorts

## Concepts

### Bubble sort

Repeatedly walk the array, swapping adjacent out-of-order elements. Each full pass "bubbles" the largest unsorted element to its final position.

```c
#include <stdio.h>

void bubble_sort(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        int swapped = 0;
        for (int i = 0; i < n - 1 - pass; i++) {
            if (arr[i] > arr[i + 1]) {
                int tmp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = tmp;
                swapped = 1;
            }
        }
        if (!swapped) {
            break; // already sorted, no point continuing
        }
    }
}
```

Worst and average case: O(n^2) comparisons and swaps. Best case (already sorted), with the `swapped` early-exit: O(n). Bubble sort is stable (equal elements keep their relative order) and in-place, but it's rarely used in practice — it does more swaps than selection sort for no benefit.

### Selection sort

Find the minimum of the unsorted remainder and swap it into place. Unlike bubble sort, it does at most `n-1` swaps total, though it always does O(n^2) comparisons regardless of input order.

```c
void selection_sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            int tmp = arr[i];
            arr[i] = arr[min_idx];
            arr[min_idx] = tmp;
        }
    }
}
```

Selection sort is O(n^2) always — it has no early exit, since it must scan the whole unsorted remainder every pass even if the array is already sorted. It's in-place but not stable in general (swapping a distant minimum into place can jump it past an equal element).

### Insertion sort

Grow a sorted prefix one element at a time, shifting larger elements right to make room. This is how most people sort a hand of playing cards.

```c
void insertion_sort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j]; // shift right
            j--;
        }
        arr[j + 1] = key;
    }
}
```

Worst case O(n^2), but best case (nearly sorted input) is O(n) — the inner `while` barely runs. Insertion sort is stable, in-place, and genuinely useful for small arrays or nearly-sorted data; many real-world hybrid sorts (like introsort's small-array fallback) use insertion sort under a size threshold.

### Merge sort: divide and conquer

Split the array in half, recursively sort each half, then merge the two sorted halves. This is the same recursive thinking from Day 25, applied to sorting.

```c
#include <stdlib.h>

void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int *L = malloc((size_t)n1 * sizeof(int));
    int *R = malloc((size_t)n2 * sizeof(int));
    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    free(L);
    free(R);
}

void merge_sort(int arr[], int left, int right) {
    if (left >= right) {
        return; // base case: 0 or 1 elements
    }
    int mid = left + (right - left) / 2;
    merge_sort(arr, left, mid);
    merge_sort(arr, mid + 1, right);
    merge(arr, left, mid, right);
}
```

Merge sort is O(n log n) in every case — worst, average, and best — because the split is always in half regardless of input order. That reliability costs O(n) extra space for the merge step, so it's not in-place. It's also stable if you write the merge with `<=` as above (ties keep the left element first).

### Comparing them

| Algorithm | Best | Average | Worst | Stable | In-place |
|---|---|---|---|---|---|
| Bubble | O(n) | O(n^2) | O(n^2) | Yes | Yes |
| Selection | O(n^2) | O(n^2) | O(n^2) | No | Yes |
| Insertion | O(n) | O(n^2) | O(n^2) | Yes | Yes |
| Merge | O(n log n) | O(n log n) | O(n log n) | Yes | No |

For small `n` (roughly under 20-30 elements), the O(n^2) sorts can beat merge sort in practice because they have lower constant overhead and better cache locality — this is exactly why real-world sorts are hybrids.

## Common pitfalls

- **Off-by-one errors in loop bounds.** `for (int i = 0; i < n - 1 - pass; i++)` in bubble sort is easy to get wrong — test with small arrays (size 0, 1, 2) to catch boundary bugs.
- **Forgetting to check `swapped` correctly**, or forgetting the early-exit optimization entirely and calling bubble sort O(n^2) even on sorted input when it doesn't need to be.
- **Leaking memory in merge sort.** Every `malloc` for `L` and `R` inside `merge` needs a matching `free` — easy to forget since it's called recursively many times.
- **Confusing stability with correctness.** An unstable sort still produces a correctly *ordered* array; it just doesn't guarantee equal elements retain their original relative order. This only matters when sorting records by one field while wanting ties to preserve another order.

## Exercises

1. **`ex1.c`** — Implement `void bubble_sort(int arr[], int n)` and `void selection_sort(int arr[], int n)`. In `main()`, sort a copy of the same test array with each and print both results plus the number of comparisons each one makes.
2. **`ex2.c`** — Implement `void insertion_sort(int arr[], int n)` and `void merge_sort(int arr[], int left, int right)` (with its `merge` helper). Sort a test array with each and verify both produce the same sorted output.
3. **`mini_project.c`** — Console sorting visualizer: implement bubble sort, insertion sort, and selection sort so that each one prints the full array state after every single comparison/swap (or shift), using a simple index-position or ASCII-bar representation (e.g. `*` characters proportional to value). Let the user pick which algorithm to watch run on a small hardcoded array (8-12 elements works well for readable output).

## How to compile & run

```bash
gcc exercises/ex1.c -o ex1 && ./ex1
gcc exercises/ex2.c -o ex2 && ./ex2
gcc exercises/mini_project.c -o sort_visualizer && ./sort_visualizer
```
