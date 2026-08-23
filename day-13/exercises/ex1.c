/*
 * Day 13 - Exercise 1
 *
 * Read a line of text from the user with fgets(), then:
 *   1. Count its length WITHOUT calling strlen() (loop until '\0').
 *   2. Count how many vowels (a, e, i, o, u, either case) it contains.
 * Print both counts.
 */

#include <stdio.h>
#include <string.h>

int main(void) {
    char line[100];

    printf("Enter a line of text: ");
    fgets(line, sizeof(line), stdin);

    // TODO: strip the trailing newline from `line` if present

    int length = 0;
    int vowels = 0;

    // TODO: loop over `line` character by character until you hit '\0'
    //       - increment `length` for every character
    //       - increment `vowels` when the character is a vowel (either case)

    printf("Length: %d\n", length);
    printf("Vowels: %d\n", vowels);

    return 0;
}
