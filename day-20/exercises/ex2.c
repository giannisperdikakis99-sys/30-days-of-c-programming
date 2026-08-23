/*
 * Exercise 2: Append to a log file
 *
 * 1. Prompt the user to type a line of text (read it with fgets from stdin).
 * 2. Open "log.txt" in append ("a") mode.
 * 3. Write the user's line to the file.
 * 4. Close the file.
 *
 * Run the program multiple times and confirm log.txt keeps growing
 * instead of being overwritten each time.
 */

#include <stdio.h>

int main(void) {
    char line[256];

    /* TODO: prompt the user and read a line into `line` with fgets(stdin) */

    /* TODO: open log.txt in append mode, check for NULL */

    /* TODO: write `line` to the file */

    /* TODO: close the file */

    return 0;
}
