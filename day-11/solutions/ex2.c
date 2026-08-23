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

    reverseArray(arr, n);

    printf("After:  ");
    printArray(arr, n);

    return 0;
}

void reverseArray(int arr[], int size) {
    for (int i = 0, j = size - 1; i < j; i++, j--) {
        int tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}
