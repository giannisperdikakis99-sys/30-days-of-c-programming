# Day 20: File I/O

Every program you've written so far has lost all its data the moment it exits. Today that changes: you'll learn to read from and write to files on disk using C's standard I/O library, so your programs can remember things between runs. This is the foundation for config files, logs, save data, and — in today's mini-project — a simple notes app that persists to a text file.

## Learning objectives

- Open and close files with `fopen`/`fclose` and understand file modes (`"r"`, `"w"`, `"a"`, `"r+"`, etc.).
- Read and write text with `fprintf`, `fgets`, and `fscanf`.
- Check for errors and end-of-file correctly (`NULL` returns, `feof`).
- Append to a file without destroying its existing contents.
- Build a small program that persists state to disk across multiple runs.

## Concepts

### Opening and closing files

`fopen` takes a filename and a mode string, and returns a `FILE *` pointer — or `NULL` if the file couldn't be opened. **Always check for `NULL`** before using the pointer; a missing file, a full disk, or a permissions problem all show up this way.

```c
#include <stdio.h>

int main(void) {
    FILE *fp = fopen("greeting.txt", "w");
    if (fp == NULL) {
        perror("fopen failed");
        return 1;
    }

    fprintf(fp, "Hello, file!\n");

    fclose(fp);
    return 0;
}
```

`fclose` flushes any buffered data to disk and releases the file handle. Forgetting to call it can mean your writes never actually reach the file.

### Common file modes

| Mode | Meaning |
|------|---------|
| `"r"` | Read; file must already exist. |
| `"w"` | Write; creates the file, or **truncates** (erases) it if it already exists. |
| `"a"` | Append; creates the file if needed, writes go to the end, existing content is kept. |
| `"r+"` | Read and write; file must already exist. |
| `"a+"` | Read and append; creates the file if needed. |

### Writing text

`fprintf` works exactly like `printf`, except the first argument is the `FILE *` to write to.

```c
FILE *fp = fopen("log.txt", "a");   /* append, don't overwrite */
if (fp != NULL) {
    fprintf(fp, "event: %s at %d\n", "startup", 12);
    fclose(fp);
}
```

### Reading text line by line

`fgets` reads a line at a time into a buffer, including the trailing `\n` if there was room, and stops at end-of-file. It returns `NULL` when there's nothing left to read — the standard way to loop over a whole file.

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    FILE *fp = fopen("greeting.txt", "r");
    if (fp == NULL) {
        perror("fopen failed");
        return 1;
    }

    char line[256];
    while (fgets(line, sizeof(line), fp) != NULL) {
        /* strip trailing newline, if present */
        line[strcspn(line, "\n")] = '\0';
        printf("read: %s\n", line);
    }

    fclose(fp);
    return 0;
}
```

`strcspn(line, "\n")` finds the index of the first `\n` in `line`, so `line[strcspn(line, "\n")] = '\0';` is a common idiom for trimming the newline `fgets` leaves in place.

### Reading formatted data

`fscanf` mirrors `scanf` but reads from a file, and is handy for structured data:

```c
FILE *fp = fopen("scores.txt", "r");
int score;
while (fscanf(fp, "%d", &score) == 1) {
    printf("score: %d\n", score);
}
fclose(fp);
```

Always check `fscanf`'s return value (the number of items successfully matched) rather than assuming the read worked.

### Rewriting a file (delete-by-rewrite pattern)

C's standard file API has no built-in "delete this one line" operation. The common pattern to remove or edit a line is: read the original file line by line, write everything you want to *keep* into a temporary file, then replace the original with the temporary file (e.g. using `remove` and `rename` from `<stdio.h>`).

```c
#include <stdio.h>

/* copies every line from src except one matching `skip_line`, into dst */
void copy_except(const char *src_path, const char *dst_path, const char *skip_line) {
    FILE *src = fopen(src_path, "r");
    FILE *dst = fopen(dst_path, "w");
    if (src == NULL || dst == NULL) return;

    char line[256];
    while (fgets(line, sizeof(line), src) != NULL) {
        char trimmed[256];
        snprintf(trimmed, sizeof(trimmed), "%s", line);
        trimmed[strcspn(trimmed, "\n")] = '\0';
        if (skip_line == NULL || strcmp(trimmed, skip_line) != 0) {
            fputs(line, dst);
        }
    }

    fclose(src);
    fclose(dst);
}
```

## Common pitfalls

- **Not checking `fopen`'s return value.** Dereferencing a `NULL` `FILE *` crashes your program; always check before using it.
- **Using `"w"` when you meant `"a"`.** `"w"` silently erases the file's previous contents — a common way to accidentally lose data.
- **Forgetting `fclose`.** Buffered writes may not hit disk until the file is closed (or the program exits normally), so a missing `fclose` can make writes appear to "disappear."
- **Off-by-one buffer sizes with `fgets`.** `fgets(buf, sizeof(buf), fp)` needs the *size of the buffer*, not the expected line length — get this wrong and you risk truncated reads, not overflows (which is exactly why `fgets` is safer than `gets`).

## Exercises

1. **`ex1.c`** — Write a program that writes three lines of your choosing to `output.txt` using `"w"` mode, then immediately reopens the file with `"r"` mode and prints every line back out to the console.
2. **`ex2.c`** — Write a program that appends a single line (read from the user with `fgets` on `stdin`) to `log.txt` using `"a"` mode, without erasing what's already there. Run it a few times and confirm the file grows.

### Mini-project: file-based notes app

**`mini_project.c`** — Build a tiny notes app backed by a text file (`notes.txt`), one note per line. It should offer a simple menu loop with three actions:

- **Add** a note (append a line to `notes.txt`).
- **List** all notes (read the file and print each line with its line number).
- **Delete** a note by its line number (rewrite the file without that line, using the copy-and-replace pattern above).

Notes should persist: run the program, add a note, exit, and run it again — the note should still be there.

## How to compile & run

```bash
gcc exercises/ex1.c -o ex1 && ./ex1
gcc exercises/ex2.c -o ex2 && ./ex2
gcc exercises/mini_project.c -o notes_app && ./notes_app
```
