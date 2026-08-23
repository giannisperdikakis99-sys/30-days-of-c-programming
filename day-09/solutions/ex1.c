#include <stdio.h>

int isEven(int n);

int main(void) {
    int count = 0;

    printf("How many numbers to check? ");
    scanf("%d", &count);

    for (int i = 0; i < count; i++) {
        int value = 0;
        printf("Enter a number: ");
        scanf("%d", &value);

        printf("%d is %s\n", value, isEven(value) ? "even" : "odd");
    }

    return 0;
}

int isEven(int n) {
    return n % 2 == 0;
}
