/*
 * Day 06 - Exercise 2
 *
 * Build a simple menu: read a single character representing an
 * operation ('a' for add, 's' for subtract, 'm' for multiply) on
 * two fixed numbers, and print the result using a switch statement.
 */

#include <stdio.h>

int main(void)
{
    int first = 10;
    int second = 4;
    char operation = '\0';

    printf("Choose operation (a=add, s=subtract, m=multiply): ");
    scanf(" %c", &operation);

    // TODO: switch on `operation` and print the result of
    //       first + second, first - second, or first * second
    //       add a default case for an unrecognized operation

    return 0;
}
