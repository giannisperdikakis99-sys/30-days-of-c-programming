#include <stdio.h>
#include <stdlib.h>

void insertion_sort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int *L = malloc((size_t)n1 * sizeof(int));
    int *R = malloc((size_t)n2 * sizeof(int));

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    free(L);
    free(R);
}

void merge_sort(int arr[], int left, int right) {
    if (left >= right) {
        return;
    }
    int mid = left + (right - left) / 2;
    merge_sort(arr, left, mid);
    merge_sort(arr, mid + 1, right);
    merge(arr, left, mid, right);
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

    insertion_sort(a, n);
    printf("insertion sort: ");
    print_array(a, n);

    merge_sort(b, 0, n - 1);
    printf("merge sort:     ");
    print_array(b, n);

    int match = 1;
    for (int i = 0; i < n; i++) {
        if (a[i] != b[i]) {
            match = 0;
            break;
        }
    }
    printf(match ? "Results match.\n" : "MISMATCH between results.\n");

    return 0;
}
