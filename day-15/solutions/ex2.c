#include <stdio.h>

int sumArray(int *arr, int size) {
    int sum = 0;
    int *p = arr;
    for (int i = 0; i < size; i++) {
        sum += *p;
        p++;
    }
    return sum;
}

int main(void) {
    int nums[] = {1, 2, 3, 4, 5};
    int total = sumArray(nums, 5);
    printf("Sum: %d\n", total);
    return 0;
}
