/*
 * Day 26 - Exercise 1: Bubble sort and selection sort
 *
 * 1. Implement `void bubble_sort(int arr[], int n)` that sorts arr in
 *    ascending order using bubble sort. Increment `comparisons` each
 *    time you compare two elements.
 *
 * 2. Implement `void selection_sort(int arr[], int n)` that sorts arr
 *    in ascending order using selection sort. Also increment
 *    `comparisons` each time you compare two elements.
 *
 * 3. In main(), sort separate copies of the same test array with each
 *    function and print the sorted result plus comparison count for
 *    each.
 */

#include <stdio.h>

long comparisons = 0;

void bubble_sort(int arr[], int n) {
    // TODO: implement bubble sort, counting comparisons
}

void selection_sort(int arr[], int n) {
    // TODO: implement selection sort, counting comparisons
}

void print_array(const int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main(void) {
    int original[] = {5, 2, 8, 1, 9, 3, 7, 4, 6};
    int n = (int)(sizeof(original) / sizeof(original[0]));

    int a[9], b[9];
    for (int i = 0; i < n; i++) {
        a[i] = original[i];
        b[i] = original[i];
    }

    comparisons = 0;
    bubble_sort(a, n);
    printf("bubble sort:    ");
    print_array(a, n);
    printf("comparisons: %ld\n", comparisons);

    comparisons = 0;
    selection_sort(b, n);
    printf("selection sort: ");
    print_array(b, n);
    printf("comparisons: %ld\n", comparisons);

    return 0;
}
