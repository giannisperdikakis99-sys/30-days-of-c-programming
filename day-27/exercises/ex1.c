/*
 * Day 27 - Exercise 1: Linear search vs. binary search
 *
 * 1. Implement `int linear_search(const int arr[], int n, int target)`
 *    returning the index of target, or -1 if not found. Increment
 *    `linear_comparisons` each time you compare an element to target.
 *
 * 2. Implement `int binary_search(const int arr[], int n, int target)`
 *    (iterative, on sorted data) returning the index of target, or -1
 *    if not found. Increment `binary_comparisons` each time you
 *    compare an element to target.
 *
 * 3. In main(), search the same sorted array for a value that exists
 *    and one that does not, printing the index and comparison count
 *    for both search functions.
 */

#include <stdio.h>

long linear_comparisons = 0;
long binary_comparisons = 0;

int linear_search(const int arr[], int n, int target) {
    // TODO: implement, counting comparisons
    return -1;
}

int binary_search(const int arr[], int n, int target) {
    // TODO: implement, counting comparisons
    return -1;
}

int main(void) {
    int sorted[] = {2, 5, 8, 12, 16, 23, 38, 45, 56, 67, 78, 89, 91, 99};
    int n = (int)(sizeof(sorted) / sizeof(sorted[0]));

    int present = 56;
    int missing = 100;

    for (int t = 0; t < 2; t++) {
        int target = (t == 0) ? present : missing;

        linear_comparisons = 0;
        int li = linear_search(sorted, n, target);

        binary_comparisons = 0;
        int bi = binary_search(sorted, n, target);

        printf("target=%d linear_index=%d (%ld comparisons) binary_index=%d (%ld comparisons)\n",
               target, li, linear_comparisons, bi, binary_comparisons);
    }

    return 0;
}
