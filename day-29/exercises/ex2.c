/*
 * Day 29 - Exercise 2: Line counter with error handling
 *
 * Takes a filename as argv[1] and counts its lines.
 *   ./ex2 somefile.txt
 *
 * TODO:
 *  1. Check argc == 2. On failure, print a usage message to stderr
 *     and return a nonzero exit code.
 *  2. Attempt to fopen(argv[1], "r"). If it fails, print an error
 *     with perror() and return a nonzero exit code (do not crash).
 *  3. On success, count the number of newline characters in the file
 *     and print the result, then fclose() the file.
 */

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    // TODO: validate argc, open file, count lines, handle errors, close file
    (void)argc;
    (void)argv;
    return 0;
}
