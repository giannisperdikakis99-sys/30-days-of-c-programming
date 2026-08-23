/*
 * Day 11 - Exercise 2
 *
 * Read an integer N (<= 100), then read N integers into an array.
 * Write a function `void reverseArray(int arr[], int size)` that reverses
 * the array in place. Print the array before and after reversing.
 */
#include <stdio.h>

#define MAX_SIZE 100

void reverseArray(int arr[], int size);
void printArray(int arr[], int size);

int main(void) {
    int arr[MAX_SIZE];
    int n = 0;

    printf("How many numbers (max %d)? ", MAX_SIZE);
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter number %d: ", i + 1);
        scanf("%d", &arr[i]);
    }

    printf("Before: ");
    printArray(arr, n);

    // TODO: call reverseArray(arr, n)

    printf("After:  ");
    printArray(arr, n);

    return 0;
}

void reverseArray(int arr[], int size) {
    // TODO: reverse arr in place (swap elements from both ends toward middle)
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}
