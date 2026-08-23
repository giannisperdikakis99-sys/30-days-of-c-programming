/*
 * Day 15 - Exercise 1
 *
 * Given the int array below, print all elements twice:
 *   1. Using index notation: arr[i]
 *   2. Using pointer arithmetic: *(ptr + i)
 * Both loops should print the same sequence of numbers.
 */

#include <stdio.h>

int main(void) {
    int arr[] = {5, 10, 15, 20, 25};
    int size = 5;

    printf("Using indexing:\n");
    // TODO: loop over arr using arr[i] and print each value

    printf("Using pointer arithmetic:\n");
    int *ptr = arr;
    // TODO: loop over arr using *(ptr + i) and print each value

    return 0;
}
