#include <stdio.h>
#include <string.h>

int main(void) {
    char line[100];

    printf("Enter a line of text: ");
    fgets(line, sizeof(line), stdin);

    size_t raw_len = strlen(line);
    if (raw_len > 0 && line[raw_len - 1] == '\n') {
        line[raw_len - 1] = '\0';
    }

    int length = 0;
    int vowels = 0;

    for (int i = 0; line[i] != '\0'; i++) {
        length++;
        char c = line[i];
        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' ||
            c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U') {
            vowels++;
        }
    }

    printf("Length: %d\n", length);
    printf("Vowels: %d\n", vowels);

    return 0;
}
