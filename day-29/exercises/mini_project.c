/*
 * Day 29 - Mini project: mini `wc` (word/line/character counter)
 *
 * Usage: ./mini_wc <filename>
 *
 * TODO:
 *  1. Check argc == 2. On failure, print a usage message to stderr
 *     and return a nonzero exit code.
 *  2. Attempt to fopen(argv[1], "r"). If it fails, print a clear
 *     error using perror() and return a nonzero exit code -- do not
 *     crash on a missing or unreadable file.
 *  3. Read the file character by character (or in chunks), counting:
 *       - lines   (count of '\n' characters)
 *       - words   (maximal runs of non-whitespace characters)
 *       - chars   (total characters read)
 *  4. Print the counts similarly to the real `wc` utility, e.g.:
 *       "  <lines>  <words>  <chars> <filename>"
 *  5. Close the file before returning.
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int main(int argc, char *argv[]) {
    // TODO: implement the mini wc tool
    (void)argc;
    (void)argv;
    return 0;
}
