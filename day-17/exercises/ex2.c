/*
 * Day 17 - Exercise 2
 *
 * Start with a dynamically allocated array of capacity 2.
 * Add at least 5 integer elements to it, using realloc to grow the
 * array's capacity whenever it becomes full (e.g. double the capacity).
 * Print the final array, then free it.
 */

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int capacity = 2;
    int count = 0;
    int *arr = malloc(capacity * sizeof(int));

    if (arr == NULL) {
        return 1;
    }

    int values[] = {10, 20, 30, 40, 50};
    int numValues = 5;

    for (int i = 0; i < numValues; i++) {
        // TODO: if count == capacity, double capacity and realloc arr
        //       (use a temporary pointer to check for NULL before
        //       reassigning arr)

        // TODO: store values[i] into arr[count] and increment count
    }

    // TODO: print all `count` elements of arr

    // TODO: free arr

    return 0;
}
