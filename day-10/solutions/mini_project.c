#include <stdio.h>

static long callCount = 0;

long factorial(int n);
long fibonacci(int n);

int main(void) {
    int choice = 0;

    do {
        printf("\n1) Factorial  2) Fibonacci  3) Quit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1 || choice == 2) {
            int n = 0;
            printf("Enter n: ");
            scanf("%d", &n);

            if (n < 0) {
                printf("n must be non-negative.\n");
                continue;
            }

            callCount = 0;
            long result = (choice == 1) ? factorial(n) : fibonacci(n);
            printf("Result = %ld (computed with %ld recursive calls)\n",
                   result, callCount);
        } else if (choice != 3) {
            printf("Invalid choice.\n");
        }

    } while (choice != 3);

    printf("Goodbye.\n");
    return 0;
}

long factorial(int n) {
    callCount++;
    if (n <= 1) {
        return 1;
    }
    return n * factorial(n - 1);
}

long fibonacci(int n) {
    callCount++;
    if (n == 0) return 0;
    if (n == 1) return 1;
    return fibonacci(n - 1) + fibonacci(n - 2);
}
