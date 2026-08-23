/*
 * Day 15 - Exercise 2
 *
 * Implement sumArray(int *arr, int size), which returns the sum of the
 * array's elements. Walk through the array using a moving pointer
 * (dereference + ptr++), NOT arr[i] indexing.
 */

#include <stdio.h>

int sumArray(int *arr, int size) {
    int sum = 0;
    // TODO: walk `arr` with a local pointer, dereferencing and
    //       incrementing it, adding each value to `sum`
    return sum;
}

int main(void) {
    int nums[] = {1, 2, 3, 4, 5};
    int total = sumArray(nums, 5);
    printf("Sum: %d\n", total);
    return 0;
}
