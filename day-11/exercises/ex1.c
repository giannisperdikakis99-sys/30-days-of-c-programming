/*
 * Day 11 - Exercise 1
 *
 * Read an integer N (<= 100), then read N integers into an array.
 * Write a function `int findMax(int arr[], int size)` that returns the
 * largest value in the array, and print the result.
 */
#include <stdio.h>

#define MAX_SIZE 100

int findMax(int arr[], int size);

int main(void) {
    int arr[MAX_SIZE];
    int n = 0;

    printf("How many numbers (max %d)? ", MAX_SIZE);
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter number %d: ", i + 1);
        scanf("%d", &arr[i]);
    }

    // TODO: call findMax(arr, n) and print the result

    return 0;
}

int findMax(int arr[], int size) {
    // TODO: return the largest value in arr[0..size-1]
    return 0;
}
