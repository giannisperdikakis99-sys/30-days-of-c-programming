#include <stdio.h>
#include <string.h>

int main(void) {
    char word1[50];
    char word2[50];

    printf("Enter first word: ");
    scanf("%49s", word1);
    printf("Enter second word: ");
    scanf("%49s", word2);

    int cmp = strcmp(word1, word2);

    if (cmp == 0) {
        printf("The words are equal.\n");
    } else if (cmp < 0) {
        printf("%s comes before %s alphabetically.\n", word1, word2);
    } else {
        printf("%s comes before %s alphabetically.\n", word2, word1);
    }

    return 0;
}
