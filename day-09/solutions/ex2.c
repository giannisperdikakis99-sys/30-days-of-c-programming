#include <stdio.h>

void printSeparator(char symbol, int length);

int main(void) {
    printSeparator('=', 20);
    printf("Report Title\n");
    printSeparator('=', 20);
    printf("Everything looks good.\n");
    printSeparator('-', 20);

    return 0;
}

void printSeparator(char symbol, int length) {
    for (int i = 0; i < length; i++) {
        putchar(symbol);
    }
    putchar('\n');
}
