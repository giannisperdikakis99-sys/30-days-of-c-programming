#include <stdio.h>

long linear_comparisons = 0;
long binary_comparisons = 0;

int linear_search(const int arr[], int n, int target) {
    for (int i = 0; i < n; i++) {
        linear_comparisons++;
        if (arr[i] == target) {
            return i;
        }
    }
    return -1;
}

int binary_search(const int arr[], int n, int target) {
    int low = 0;
    int high = n - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        binary_comparisons++;
        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

int main(void) {
    int sorted[] = {2, 5, 8, 12, 16, 23, 38, 45, 56, 67, 78, 89, 91, 99};
    int n = (int)(sizeof(sorted) / sizeof(sorted[0]));

    int present = 56;
    int missing = 100;

    for (int t = 0; t < 2; t++) {
        int target = (t == 0) ? present : missing;

        linear_comparisons = 0;
        int li = linear_search(sorted, n, target);

        binary_comparisons = 0;
        int bi = binary_search(sorted, n, target);

        printf("target=%d linear_index=%d (%ld comparisons) binary_index=%d (%ld comparisons)\n",
               target, li, linear_comparisons, bi, binary_comparisons);
    }

    return 0;
}
