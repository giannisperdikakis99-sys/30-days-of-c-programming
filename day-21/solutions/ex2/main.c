#include <stdio.h>
#include "stringutils.h"

int main(void) {
    char word[] = "Hello, World!";

    printf("vowels in \"%s\": %d\n", word, count_vowels(word));

    reverse_string(word);
    printf("reversed: %s\n", word);

    return 0;
}
