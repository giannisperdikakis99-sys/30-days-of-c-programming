#include <stdio.h>

int main(void)
{
    double a = 0.0;
    double b = 0.0;

    printf("Enter first number: ");
    scanf("%lf", &a);

    printf("Enter second number: ");
    scanf("%lf", &b);

    printf("Sum: %.2f\n", a + b);
    printf("Difference: %.2f\n", a - b);
    printf("Average: %.2f\n", (a + b) / 2);

    return 0;
}
