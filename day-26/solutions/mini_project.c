#include <stdio.h>

#define ARRAY_SIZE 10

void print_bars(const int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%2d: ", arr[i]);
        for (int stars = 0; stars < arr[i]; stars++) {
            putchar('*');
        }
        putchar('\n');
    }
    printf("--------------------\n");
}

void bubble_sort_visual(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        int swapped = 0;
        for (int i = 0; i < n - 1 - pass; i++) {
            if (arr[i] > arr[i + 1]) {
                int tmp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = tmp;
                swapped = 1;
                print_bars(arr, n);
            }
        }
        if (!swapped) {
            break;
        }
    }
}

void insertion_sort_visual(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
            print_bars(arr, n);
        }
        arr[j + 1] = key;
        print_bars(arr, n);
    }
}

void selection_sort_visual(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            int tmp = arr[i];
            arr[i] = arr[min_idx];
            arr[min_idx] = tmp;
            print_bars(arr, n);
        }
    }
}

int main(void) {
    int data[ARRAY_SIZE] = {8, 3, 9, 1, 6, 2, 7, 4, 10, 5};

    printf("Console Sorting Visualizer\n");
    printf("1. Bubble sort\n");
    printf("2. Insertion sort\n");
    printf("3. Selection sort\n");
    printf("Choice: ");

    int choice = 0;
    if (scanf("%d", &choice) != 1) {
        fprintf(stderr, "Invalid input.\n");
        return 1;
    }

    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = data[i];
    }

    printf("\nStarting state:\n");
    print_bars(arr, ARRAY_SIZE);

    switch (choice) {
        case 1:
            bubble_sort_visual(arr, ARRAY_SIZE);
            break;
        case 2:
            insertion_sort_visual(arr, ARRAY_SIZE);
            break;
        case 3:
            selection_sort_visual(arr, ARRAY_SIZE);
            break;
        default:
            fprintf(stderr, "Unknown choice: %d\n", choice);
            return 1;
    }

    printf("Final sorted state:\n");
    print_bars(arr, ARRAY_SIZE);

    return 0;
}
