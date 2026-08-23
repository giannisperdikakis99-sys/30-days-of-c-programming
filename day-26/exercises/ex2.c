/*
 * Day 26 - Exercise 2: Insertion sort and merge sort
 *
 * 1. Implement `void insertion_sort(int arr[], int n)`.
 *
 * 2. Implement `void merge(int arr[], int left, int mid, int right)`
 *    and `void merge_sort(int arr[], int left, int right)` (classic
 *    divide-and-conquer merge sort). Remember to free any memory you
 *    allocate inside merge().
 *
 * 3. In main(), sort separate copies of the same test array with each
 *    and verify they produce identical, correctly sorted output.
 */

#include <stdio.h>
#include <stdlib.h>

void insertion_sort(int arr[], int n) {
    // TODO: implement insertion sort
}

void merge(int arr[], int left, int mid, int right) {
    // TODO: merge two sorted halves arr[left..mid] and arr[mid+1..right]
}

void merge_sort(int arr[], int left, int right) {
    // TODO: recursively split and merge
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

    insertion_sort(a, n);
    printf("insertion sort: ");
    print_array(a, n);

    merge_sort(b, 0, n - 1);
    printf("merge sort:     ");
    print_array(b, n);

    int match = 1;
    for (int i = 0; i < n; i++) {
        if (a[i] != b[i]) {
            match = 0;
            break;
        }
    }
    printf(match ? "Results match.\n" : "MISMATCH between results.\n");

    return 0;
}
