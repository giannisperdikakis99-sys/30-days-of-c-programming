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

    printf("Max = %d\n", findMax(arr, n));

    return 0;
}

int findMax(int arr[], int size) {
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}
