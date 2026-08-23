/*
 * Day 07 - Exercise 2
 *
 * Pick a fixed secret number (e.g. 42). Use a `do-while` loop to:
 *   1. Ask the user to guess the number.
 *   2. Print "Too high!" or "Too low!" depending on their guess.
 *   3. Repeat until they guess correctly, then print a success message.
 */
#include <stdio.h>

int main(void) {
    const int secret = 42;
    int guess = 0;

    // TODO: replace this with a do-while loop that:
    //   - prompts the user for a guess
    //   - reads it with scanf
    //   - prints "Too high!" or "Too low!" as appropriate
    //   - keeps looping until guess == secret
    (void)guess; // placeholder so the unused variable doesn't warn

    printf("You guessed it! The number was %d.\n", secret);
    return 0;
}
