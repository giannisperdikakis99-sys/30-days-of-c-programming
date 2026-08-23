#include <stdio.h>

int main(void) {
    int arr[] = {5, 10, 15, 20, 25};
    int size = 5;

    printf("Using indexing:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Using pointer arithmetic:\n");
    int *ptr = arr;
    for (int i = 0; i < size; i++) {
        printf("%d ", *(ptr + i));
    }
    printf("\n");

    return 0;
}
