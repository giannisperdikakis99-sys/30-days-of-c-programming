/*
 * Day 29 - Exercise 1: Validated command-line arguments
 *
 * Requires exactly two command-line arguments: a name and an age.
 *   ./ex1 Ada 36
 *
 * TODO:
 *  1. Check argc == 3 (program name + name + age). On failure, print
 *     a usage message to stderr and return a nonzero exit code.
 *  2. Parse argv[2] as an integer using strtol, rejecting non-numeric
 *     input (trailing garbage) and negative ages. On failure, print
 *     an error to stderr and return a nonzero exit code.
 *  3. On success, print: "Hello, <name>! You are <age> years old."
 */

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    // TODO: validate argc, parse and validate argv[2] as age, print greeting
    (void)argc;
    (void)argv;
    return 0;
}
