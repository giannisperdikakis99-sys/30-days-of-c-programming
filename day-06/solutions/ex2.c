#include <stdio.h>

int main(void)
{
    int first = 10;
    int second = 4;
    char operation = '\0';

    printf("Choose operation (a=add, s=subtract, m=multiply): ");
    scanf(" %c", &operation);

    switch (operation) {
        case 'a':
            printf("Result: %d\n", first + second);
            break;
        case 's':
            printf("Result: %d\n", first - second);
            break;
        case 'm':
            printf("Result: %d\n", first * second);
            break;
        default:
            printf("Unrecognized operation '%c'\n", operation);
            break;
    }

    return 0;
}
