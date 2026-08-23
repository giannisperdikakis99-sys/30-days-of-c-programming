/*
 * Day 13 - Exercise 2
 *
 * Read two words from the user and use strcmp() to determine:
 *   - if they are equal
 *   - otherwise, which one comes first alphabetically
 */

#include <stdio.h>
#include <string.h>

int main(void) {
    char word1[50];
    char word2[50];

    printf("Enter first word: ");
    scanf("%49s", word1);
    printf("Enter second word: ");
    scanf("%49s", word2);

    // TODO: use strcmp(word1, word2) to compare the two words
    //       - if equal, print "The words are equal."
    //       - if word1 comes first alphabetically, say so
    //       - otherwise, say word2 comes first

    return 0;
}
