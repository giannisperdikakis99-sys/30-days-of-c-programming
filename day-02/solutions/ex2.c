#include <stdio.h>

int main(void)
{
    printf("int:    %zu bytes\n", sizeof(int));
    printf("float:  %zu bytes\n", sizeof(float));
    printf("double: %zu bytes\n", sizeof(double));
    printf("char:   %zu bytes\n", sizeof(char));
    printf("long:   %zu bytes\n", sizeof(long));

    int total = 7;
    int count = 2;

    int integer_division = total / count;
    double precise_division = (double)total / count;

    printf("Integer division: %d\n", integer_division);
    printf("Precise division: %.1f\n", precise_division);

    return 0;
}
