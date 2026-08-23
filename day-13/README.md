# Day 13: Strings & string.h

Text is everywhere in real programs — names, file paths, user input, error messages — and in C, text is just an array of `char` with a `'\0'` terminator at the end. There's no built-in string type with a `.length()` method, which means you're responsible for managing that terminator and the buffer size yourself. Today you'll learn how C represents strings in memory and how to manipulate them safely using the standard `<string.h>` library.

## Learning objectives

- Understand how a C string is represented in memory (a `char` array terminated by `'\0'`)
- Read and write strings safely with `fgets`, avoiding the classic `gets`/buffer-overflow trap
- Use core `<string.h>` functions: `strlen`, `strcpy`/`strncpy`, `strcat`/`strncat`, `strcmp`, `strchr`, `strstr`
- Iterate over a string's characters using array indexing and understand why the terminator matters
- Recognize common string bugs: missing terminators, buffer overflows, and off-by-one errors

## Concepts

### What a C string actually is

A C string is not a special type — it's a `char` array where the character `'\0'` (the null byte, value 0) marks the end. Everything in `<string.h>` relies on that convention: functions scan forward until they hit `'\0'`.

```c
#include <stdio.h>

int main(void) {
    char greeting[6] = {'H', 'e', 'l', 'l', 'o', '\0'};
    printf("%s\n", greeting); // prints Hello

    char greeting2[] = "Hello"; // compiler adds the '\0' automatically
    printf("length of array: %zu\n", sizeof(greeting2)); // 6, not 5!
    return 0;
}
```

`sizeof(greeting2)` is 6 because it counts the hidden `'\0'`. This distinction — array *capacity* vs. string *content length* — is the source of many bugs, so keep it in mind throughout.

### Reading strings safely

Never use `gets()` — it has no way to know your buffer size and will happily write past the end of it. Use `fgets` instead, which takes a maximum size:

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char name[50];
    printf("Enter your name: ");
    fgets(name, sizeof(name), stdin);

    // fgets keeps the trailing newline; strip it if present
    size_t len = strlen(name);
    if (len > 0 && name[len - 1] == '\n') {
        name[len - 1] = '\0';
    }

    printf("Hello, %s!\n", name);
    return 0;
}
```

### Measuring and copying: strlen, strcpy, strncpy

`strlen` returns the number of characters before the terminator (not counting it). `strcpy` copies a string but does **not** check the destination's size — prefer `strncpy` (or manually bound your copies) when the source might be untrusted or long.

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char src[] = "Programming";
    char dest[20];

    printf("strlen(src) = %zu\n", strlen(src));

    strcpy(dest, src);           // fine here because dest is big enough
    printf("dest = %s\n", dest);

    char small[6];
    strncpy(small, src, sizeof(small) - 1); // leave room for '\0'
    small[sizeof(small) - 1] = '\0';        // strncpy doesn't guarantee termination
    printf("small = %s\n", small);
    return 0;
}
```

### Joining strings: strcat / strncat

`strcat` appends one string to another, in place. The destination buffer must already have enough room for both strings plus the terminator.

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char buffer[30] = "Hello, ";
    strcat(buffer, "world!");
    printf("%s\n", buffer); // Hello, world!

    char safe[30] = "Hello, ";
    strncat(safe, "world, this is long", sizeof(safe) - strlen(safe) - 1);
    printf("%s\n", safe);
    return 0;
}
```

### Comparing strings: strcmp

You cannot compare C strings with `==` — that compares pointers (addresses), not contents. Use `strcmp`, which returns `0` when the strings are equal, negative if the first is "less than" the second alphabetically, and positive otherwise.

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char a[] = "apple";
    char b[] = "banana";

    if (strcmp(a, b) == 0) {
        printf("equal\n");
    } else if (strcmp(a, b) < 0) {
        printf("%s comes before %s\n", a, b);
    } else {
        printf("%s comes after %s\n", a, b);
    }
    return 0;
}
```

### Searching inside strings: strchr and strstr

`strchr` finds the first occurrence of a character; `strstr` finds the first occurrence of a substring. Both return a pointer to where the match starts, or `NULL` if not found.

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char text[] = "the quick brown fox";

    char *at = strchr(text, 'q');
    if (at != NULL) {
        printf("found 'q' at index %ld\n", at - text);
    }

    char *word = strstr(text, "brown");
    if (word != NULL) {
        printf("found substring: %s\n", word); // prints "brown fox"
    }
    return 0;
}
```

### Walking a string manually

Because a string is just an array, you can process it character by character with a loop, which is useful for tasks `<string.h>` doesn't cover directly (like counting vowels or checking a palindrome).

```c
#include <stdio.h>

int main(void) {
    char word[] = "hello";
    int vowels = 0;

    for (int i = 0; word[i] != '\0'; i++) {
        char c = word[i];
        if (c=='a'||c=='e'||c=='i'||c=='o'||c=='u') {
            vowels++;
        }
    }
    printf("vowel count: %d\n", vowels);
    return 0;
}
```

## Common pitfalls

- **Forgetting the null terminator** when building a string by hand (e.g., filling a `char` array in a loop) — every `<string.h>` function will read past the end looking for `'\0'` that isn't there.
- **Confusing array size with string length** — `sizeof(arr)` gives total bytes allocated, `strlen(arr)` gives characters before `'\0'`. They are rarely the same number.
- **Using `strcpy`/`strcat` on buffers that might be too small** — always make sure the destination has room for the source plus the terminator, or use the bounded `n` variants.
- **Comparing strings with `==`** instead of `strcmp` — this compiles fine but compares addresses, not content, and will almost never do what you expect.

## Exercises

1. **ex1.c** — Write a program that reads a line of text from the user and reports its length (without using `strlen`, count manually) plus how many vowels it contains.
2. **ex2.c** — Write a program that reads two words from the user and prints whether they are equal, and if not, which one comes first alphabetically, using `strcmp`.
3. **mini_project.c** — not applicable for Day 13.

## How to compile & run

```bash
gcc -Wall -Wextra -std=c99 exercises/ex1.c -o ex1 && ./ex1
gcc -Wall -Wextra -std=c99 exercises/ex2.c -o ex2 && ./ex2
```
