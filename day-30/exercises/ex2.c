/*
 * Day 30 - Exercise 2: Persisting an array of strings
 *
 * 1. Implement `int save_names(const char *filename, char names[][50], int count)`
 *    that writes each name to its own line in the file. Return 1 on
 *    success, 0 on failure (e.g. fopen fails).
 *
 * 2. Implement `int load_names(const char *filename, char names[][50], int max)`
 *    that reads up to `max` names (one per line) from the file into
 *    `names`, stripping trailing newlines. If the file doesn't exist,
 *    return 0 (an empty/absent file is not a crash-worthy error) --
 *    do not treat a missing file as a fatal error.
 *    Return the number of names actually loaded.
 *
 * 3. In main(), save a few sample names, then load them back into a
 *    fresh array and print what was loaded to confirm the round trip.
 */

#include <stdio.h>
#include <string.h>

int save_names(const char *filename, char names[][50], int count) {
    // TODO: write each name on its own line
    return 0;
}

int load_names(const char *filename, char names[][50], int max) {
    // TODO: read up to `max` lines into names, strip trailing newline,
    // return 0 gracefully if the file can't be opened
    return 0;
}

int main(void) {
    char to_save[3][50] = {"Ada Lovelace", "Grace Hopper", "Alan Turing"};
    save_names("names.txt", to_save, 3);

    char loaded[10][50];
    int loaded_count = load_names("names.txt", loaded, 10);

    printf("Loaded %d name(s):\n", loaded_count);
    for (int i = 0; i < loaded_count; i++) {
        printf("  %s\n", loaded[i]);
    }

    return 0;
}
