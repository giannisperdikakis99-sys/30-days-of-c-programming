/*
 * Day 17 - Exercise 1
 *
 * Ask the user how many integers they want to enter.
 * malloc an array of that many ints, read the numbers into it,
 * print their sum, then free the array.
 */

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n;

    printf("How many numbers? ");
    scanf("%d", &n);

    // TODO: malloc an array of n ints, check it against NULL

    // TODO: loop n times, reading an int into each slot (scanf("%d", &arr[i]))

    int sum = 0;
    // TODO: loop over the array, adding each value to sum

    printf("Sum: %d\n", sum);

    // TODO: free the array

    return 0;
}
