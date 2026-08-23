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
        if (count == capacity) {
            capacity *= 2;
            int *bigger = realloc(arr, capacity * sizeof(int));
            if (bigger == NULL) {
                free(arr);
                return 1;
            }
            arr = bigger;
        }

        arr[count] = values[i];
        count++;
    }

    for (int i = 0; i < count; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(arr);

    return 0;
}
