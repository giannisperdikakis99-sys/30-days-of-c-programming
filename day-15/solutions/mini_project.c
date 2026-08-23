#include <stdio.h>
#include <string.h>

int isPalindrome(const char *str) {
    const char *start = str;
    const char *end = str + strlen(str) - 1;

    while (start < end) {
        if (*start != *end) {
            return 0;
        }
        start++;
        end--;
    }
    return 1;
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
