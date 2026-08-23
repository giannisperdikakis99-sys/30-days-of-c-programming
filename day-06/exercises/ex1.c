/*
 * Day 06 - Exercise 1
 *
 * Read an integer from 1-7 from the user and print the
 * corresponding day-of-week name using a switch statement, with a
 * default case for out-of-range input.
 */

#include <stdio.h>

int main(void)
{
    int day = 0;

    printf("Enter a number 1-7: ");
    scanf("%d", &day);

    // TODO: switch on `day`, print "Monday".."Sunday" for 1-7,
    //       and "Invalid day" in the default case

    return 0;
}
