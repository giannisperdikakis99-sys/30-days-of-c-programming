#include <stdio.h>

long comparisons = 0;

void bubble_sort(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        int swapped = 0;
        for (int i = 0; i < n - 1 - pass; i++) {
            comparisons++;
            if (arr[i] > arr[i + 1]) {
                int tmp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = tmp;
                swapped = 1;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

void selection_sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            int tmp = arr[i];
            arr[i] = arr[min_idx];
            arr[min_idx] = tmp;
        }
    }
}

void print_array(const int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main(void) {
    int original[] = {5, 2, 8, 1, 9, 3, 7, 4, 6};
    int n = (int)(sizeof(original) / sizeof(original[0]));

    int a[9], b[9];
    for (int i = 0; i < n; i++) {
        a[i] = original[i];
        b[i] = original[i];
    }

    comparisons = 0;
    bubble_sort(a, n);
    printf("bubble sort:    ");
    print_array(a, n);
    printf("comparisons: %ld\n", comparisons);

    comparisons = 0;
    selection_sort(b, n);
    printf("selection sort: ");
    print_array(b, n);
    printf("comparisons: %ld\n", comparisons);

    return 0;
}
