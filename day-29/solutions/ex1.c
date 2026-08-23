#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <name> <age>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *name = argv[1];

    errno = 0;
    char *endptr;
    long age = strtol(argv[2], &endptr, 10);

    if (endptr == argv[2] || *endptr != '\0') {
        fprintf(stderr, "Error: '%s' is not a valid integer age.\n", argv[2]);
        return EXIT_FAILURE;
    }
    if (errno == ERANGE) {
        fprintf(stderr, "Error: age '%s' is out of range.\n", argv[2]);
        return EXIT_FAILURE;
    }
    if (age < 0) {
        fprintf(stderr, "Error: age cannot be negative (%ld).\n", age);
        return EXIT_FAILURE;
    }

    printf("Hello, %s! You are %ld years old.\n", name, age);
    return EXIT_SUCCESS;
}
