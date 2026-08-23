/*
 * Day 10 - Mini Project: Recursive factorial/Fibonacci calculator
 *
 * 1. Show a menu: 1) Factorial  2) Fibonacci  3) Quit
 * 2. If the user picks factorial or fibonacci, ask for n and compute it
 *    using a recursive function. Reject negative n with a friendly message.
 * 3. Bonus: count how many recursive calls were made and print it.
 * 4. Repeat until the user chooses Quit.
 */
#include <stdio.h>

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

            // TODO: validate n >= 0, then call factorial(n) or fibonacci(n)
            //       and print the result
        }
        // TODO: handle choice == 3 to exit, and invalid choices

    } while (choice != 3);

    return 0;
}

long factorial(int n) {
    // TODO: implement recursively
    return 0;
}

long fibonacci(int n) {
    // TODO: implement recursively
    return 0;
}
