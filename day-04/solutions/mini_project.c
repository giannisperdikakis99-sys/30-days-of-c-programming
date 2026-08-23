#include <stdio.h>

int main(void)
{
    double first = 0.0;
    double second = 0.0;
    char op = '\0';

    printf("Enter first number: ");
    scanf("%lf", &first);

    printf("Enter operator (+, -, *, /): ");
    scanf(" %c", &op);

    printf("Enter second number: ");
    scanf("%lf", &second);

    switch (op) {
        case '+':
            printf("Result: %.2f\n", first + second);
            break;
        case '-':
            printf("Result: %.2f\n", first - second);
            break;
        case '*':
            printf("Result: %.2f\n", first * second);
            break;
        case '/':
            if (second == 0.0) {
                printf("Error: division by zero.\n");
            } else {
                printf("Result: %.2f\n", first / second);
            }
            break;
        default:
            printf("Error: unrecognized operator '%c'.\n", op);
            break;
    }

    return 0;
}
