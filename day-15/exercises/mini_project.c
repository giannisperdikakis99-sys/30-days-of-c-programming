/*
 * Day 15 - Mini Project: Palindrome Checker
 *
 * Read a word from the user and determine whether it is a palindrome
 * (reads the same forwards and backwards), e.g. "level", "radar".
 *
 * Requirement: use TWO POINTERS -- one starting at the first character,
 * one starting at the last character -- and move them toward each other,
 * comparing characters as you go, using pointer arithmetic rather than
 * array indexing.
 */

#include <stdio.h>
#include <string.h>

int isPalindrome(const char *str) {
    // TODO: set up a `start` pointer at the first character and an
    //       `end` pointer at the last character (str + strlen(str) - 1)
    // TODO: while start < end:
    //         - if *start != *end, return 0 (not a palindrome)
    //         - otherwise advance start forward and end backward
    // TODO: if the loop finishes without mismatches, return 1

    return 0;
}

int main(void) {
    char word[100];

    printf("Enter a word: ");
    scanf("%99s", word);

    if (isPalindrome(word)) {
        printf("\"%s\" is a palindrome.\n", word);
    } else {
        printf("\"%s\" is not a palindrome.\n", word);
    }

    return 0;
}
