#include <stdio.h>

int main(void) {
    const int secret = 42;
    int guess = 0;

    do {
        printf("Guess the number: ");
        scanf("%d", &guess);

        if (guess > secret) {
            printf("Too high!\n");
        } else if (guess < secret) {
            printf("Too low!\n");
        }
    } while (guess != secret);

    printf("You guessed it! The number was %d.\n", secret);
    return 0;
}
