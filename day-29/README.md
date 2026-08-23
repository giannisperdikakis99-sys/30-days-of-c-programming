# Day 29: Command-line arguments & error handling

Every real C program you've run from a terminal — including `gcc` itself — takes command-line arguments and has to handle things going wrong: missing files, bad input, out-of-memory. Today you'll learn how `argc`/`argv` work, how to parse and validate command-line input, and how to handle errors properly using return codes, `errno`, `perror`, and `exit`. The mini-project ties it together into a real command-line tool: a mini `wc` (word/line/character counter) that takes a filename as an argument and handles the file-not-found case gracefully instead of crashing.

## Learning objectives

- Explain what `argc` and `argv` contain and how to read command-line arguments safely
- Validate argument count and content before using them, and print a usage message on misuse
- Use `errno`, `perror`, and `strerror` to report the specific reason a system call failed
- Distinguish recoverable errors (report and continue or exit cleanly) from programmer errors (assertions/bugs)
- Return meaningful exit codes from `main` so shell scripts and other tools can detect success/failure

## Concepts

### `argc` and `argv`

`main` can be declared to receive the command line: `argc` is the argument count (including the program name), and `argv` is an array of C strings, `argv[argc]` is guaranteed to be `NULL`.

```c
#include <stdio.h>

int main(int argc, char *argv[]) {
    printf("Program name: %s\n", argv[0]);
    printf("Argument count: %d\n", argc);

    for (int i = 1; i < argc; i++) {
        printf("argv[%d] = %s\n", i, argv[i]);
    }

    return 0;
}
```

Run as `./prog hello 42`, this prints `argc = 3` and `argv[0] = "./prog"`, `argv[1] = "hello"`, `argv[2] = "42"`. Every argument arrives as a string — even `"42"` — so numeric arguments need explicit conversion (with `strtol`/`atoi`) and validation.

### Validating argument count and content

Always check `argc` before indexing into `argv`, and print a clear usage message to `stderr` (not `stdout`) when the program is misused:

```c
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1; // nonzero exit code signals failure to the shell
    }

    printf("Would process file: %s\n", argv[1]);
    return 0;
}
```

For numeric arguments, `strtol` is safer than `atoi` because it reports whether conversion succeeded:

```c
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

int parse_int_arg(const char *str, long *out) {
    errno = 0;
    char *endptr;
    long value = strtol(str, &endptr, 10);

    if (endptr == str) {
        return 0; // no digits were converted at all
    }
    if (*endptr != '\0') {
        return 0; // trailing garbage after the number, e.g. "42abc"
    }
    if (errno == ERANGE) {
        return 0; // value out of range for `long`
    }

    *out = value;
    return 1; // success
}
```

`atoi` silently returns 0 both for the string `"0"` and for garbage input like `"banana"` — you can't tell success from failure. `strtol` lets you check.

### `errno`, `perror`, and `strerror`

Many standard library and system calls (`fopen`, `malloc` on some platforms, POSIX calls) set the global `errno` on failure to indicate *why* it failed. `perror` prints a message plus the human-readable reason; `strerror` gives you that reason as a string you can format yourself.

```c
#include <stdio.h>
#include <errno.h>
#include <string.h>

int main(void) {
    FILE *fp = fopen("does_not_exist.txt", "r");
    if (fp == NULL) {
        perror("fopen failed");                         // e.g. "fopen failed: No such file or directory"
        fprintf(stderr, "errno was: %d (%s)\n", errno, strerror(errno));
        return 1;
    }

    fclose(fp);
    return 0;
}
```

`perror(prefix)` prints `prefix: <description of errno>` to `stderr`. Always check `errno` **immediately** after the call that might have set it — any subsequent library call (even something like `printf`) is allowed to change `errno`.

### Choosing how to fail

- **Recoverable, expected conditions** (file missing, bad user input) — report clearly via `stderr` and either return a sentinel/error code so the caller decides what to do, or exit with a nonzero status if `main` has nowhere left to hand the error.
- **Programmer errors / broken invariants** (an internal function received an impossible argument, a "this should never happen" state) — `assert()` from `<assert.h>` during development, since it aborts immediately and points at the exact line.
- **Exit codes matter.** By convention, `0` means success and any nonzero value means failure; scripts and CI pipelines rely on this via `$?` in the shell. Use the `EXIT_SUCCESS` and `EXIT_FAILURE` macros from `<stdlib.h>` for portability and clarity when you don't need a specific nonzero code.

```c
#include <stdlib.h>
#include <stdio.h>

int main(void) {
    FILE *fp = fopen("config.txt", "r");
    if (fp == NULL) {
        perror("could not open config.txt");
        return EXIT_FAILURE;
    }
    fclose(fp);
    return EXIT_SUCCESS;
}
```

## Common pitfalls

- **Indexing `argv` before checking `argc`.** `argv[1]` is out-of-bounds access (undefined behavior) if the user ran the program with no arguments. Always validate `argc` first.
- **Using `atoi` for input you don't control.** It gives no way to detect failure — `atoi("oops")` silently returns `0`, indistinguishable from a real `0`. Use `strtol` and check `endptr`/`errno`.
- **Printing errors to `stdout` instead of `stderr`.** Error messages belong on `stderr` so they aren't mixed into piped/redirected program output.
- **Checking `errno` without checking the function's own failure return first.** `errno` is only meaningful *after* a call has indicated failure (e.g. `fopen` returned `NULL`); it can hold a stale value from an earlier, unrelated call otherwise.

## Exercises

1. **`ex1.c`** — Write a program that requires exactly two command-line arguments: a name (string) and an age (integer). Validate `argc`, use `strtol` to parse and validate the age (reject non-numeric or negative input), and print a greeting like `Hello, <name>! You are <age> years old.` On any validation failure, print a usage message to `stderr` and return a nonzero exit code.
2. **`ex2.c`** — Write a program that takes a filename as `argv[1]` and attempts to open it for reading. If `argc` is wrong or `fopen` fails, print a clear error to `stderr` using `perror` and exit with a nonzero status. If it opens successfully, count and print the number of lines in the file, then close it.
3. **`mini_project.c`** — Mini `wc`: a command-line word/line/character counter. Takes exactly one argument, a filename. Validates `argc`, opens the file, and handles a missing/unreadable file gracefully (clear `stderr` message via `perror`, nonzero exit, no crash). On success, reads the file and prints its line count, word count, and character count, formatted similarly to the real `wc` utility.

## How to compile & run

```bash
gcc exercises/ex1.c -o ex1 && ./ex1 Ada 36
gcc exercises/ex2.c -o ex2 && ./ex2 ex2.c
gcc exercises/mini_project.c -o mini_wc && ./mini_wc mini_project.c
```
