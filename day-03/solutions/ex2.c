#include <stdio.h>

int main(void)
{
    int age = 19;
    int has_ticket = 1;

    int can_enter = (age >= 16) && has_ticket;

    printf("Can enter: %d\n", can_enter);

    return 0;
}
