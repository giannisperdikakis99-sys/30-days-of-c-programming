# Day 30: Capstone project — Contact Book

This is it — the last day. Instead of a normal lesson, today is a project brief: build a small but complete command-line contact book manager that pulls together nearly everything from the last 29 days — structs, arrays, strings, pointers, file I/O, multi-file organization, and now command-line-tool error handling. There's no new syntax to learn here. The goal is to practice *composing* the tools you already have into something that behaves like a real program: it starts up, loads its data, does useful work in a loop, and saves its state before it exits.

## Learning objectives

- Design a struct-based data model and an array (or linked list) to hold many records in memory
- Persist structured data to disk with file I/O and reload it correctly on the next run
- Build a menu-driven command loop that validates user input and doesn't crash on bad input
- Organize a non-trivial program across multiple `.c`/`.h` files with clean interfaces
- Manage dynamic memory (if you choose a linked list or dynamic array) without leaks

## Requirements

Build a **contact book**: a program that stores contacts (each with at least a name, a phone number, and an email) and lets the user manage them from a menu, with the list saved to a file between runs.

Your program must:

1. **Store contacts in a struct.** At minimum: `char name[50]`, `char phone[20]`, `char email[50]`. Use a fixed-size array of structs (simplest) or a singly linked list (more practice with Day 23's material) — either is acceptable.
2. **Present a menu-driven loop** that repeats until the user chooses to quit. At minimum, support:
   - Add a contact
   - List all contacts
   - Search for a contact by name
   - Delete a contact by name
   - Save and quit
3. **Persist to a file.** On startup, load existing contacts from a data file (if it exists — handle the missing-file case gracefully, just as in Day 29, by starting with an empty contact list rather than crashing). On "save and quit" (and ideally after every add/delete), write the current contact list back to the file.
4. **Validate input.** Reject empty names, handle `scanf`/`fgets` input edge cases (leftover newlines in the input buffer are the classic trap — see Common pitfalls), and don't crash on unexpected input like an empty search query.
5. **Be organized across files.** Split the struct definition and function declarations into a header (e.g. `contacts.h`), the implementation into a `.c` file (e.g. `contacts.c`), and keep `main()` — the menu loop — in its own `main.c`. This is the multi-file discipline from Day 21 applied for real.
6. **Free any dynamically allocated memory** before exiting, if you used a linked list or dynamic array.

## Design overview

A reasonable architecture:

```
contacts.h   - struct Contact definition, function prototypes
contacts.c   - add_contact, list_contacts, find_contact, delete_contact,
               save_contacts, load_contacts
main.c       - the menu loop: read a choice, dispatch to the right function
```

`contacts.h` might look like:

```c
#ifndef CONTACTS_H
#define CONTACTS_H

#define MAX_CONTACTS 100
#define NAME_LEN 50
#define PHONE_LEN 20
#define EMAIL_LEN 50

typedef struct {
    char name[NAME_LEN];
    char phone[PHONE_LEN];
    char email[EMAIL_LEN];
} Contact;

int load_contacts(const char *filename, Contact contacts[], int max);
int save_contacts(const char *filename, const Contact contacts[], int count);
int add_contact(Contact contacts[], int count, int max, Contact new_contact);
int find_contact(const Contact contacts[], int count, const char *name);
int delete_contact(Contact contacts[], int count, const char *name);
void list_contacts(const Contact contacts[], int count);

#endif
```

A plain-text, one-line-per-field save format is easiest to debug (open the file and read it yourself); a delimited format like `name,phone,email` per line also works well if you're comfortable with `strtok`/`sscanf`. Either is fine — prioritize correctness and graceful error handling over format cleverness.

The menu loop in `main.c` should look roughly like:

```c
int count = load_contacts(DATA_FILE, contacts, MAX_CONTACTS);

int running = 1;
while (running) {
    print_menu();
    int choice = read_menu_choice();

    switch (choice) {
        case 1: /* add */     break;
        case 2: /* list */    break;
        case 3: /* search */  break;
        case 4: /* delete */  break;
        case 5:
            save_contacts(DATA_FILE, contacts, count);
            running = 0;
            break;
        default:
            printf("Invalid choice, try again.\n");
    }
}
```

## Common pitfalls

- **Mixing `scanf("%d", ...)` and `fgets`/`scanf("%s", ...)` in the same loop.** `scanf("%d", ...)` leaves the trailing `\n` in the input buffer, which the next `fgets` call immediately reads as an empty line. Consume the leftover newline (e.g. with a throwaway `getchar()` or by reading the whole line and parsing it yourself) after every `scanf("%d", ...)`.
- **Using `gets()` or unbounded `scanf("%s", ...)`.** Always bound string reads to your buffer size (`fgets(buf, sizeof(buf), stdin)`, or `scanf("%49s", buf)` for a 50-byte buffer) to avoid buffer overflows.
- **Forgetting to strip the trailing newline `fgets` leaves in the buffer** before comparing or storing a name — `strcmp("Ada\n", "Ada")` will never match.
- **Losing data by not saving after every mutation**, or by saving in a format you can't reliably parse back (e.g. using a plain comma delimiter when a name might itself contain a comma).
- **Leaking memory** if you used a linked list or dynamic array and don't free every node/block before exiting, especially on early-return error paths.

## Exercises

1. **`ex1.c`** — Define the `Contact` struct (name/phone/email) and write `void print_contact(const Contact *c)`. Build a small fixed array of 3 sample contacts in `main()`, populate it, and print each one using your function.
2. **`ex2.c`** — Practice the persistence half in isolation: write `int save_names(const char *filename, char names[][50], int count)` and `int load_names(const char *filename, char names[][50], int max)` for a simple array of name strings, handling a missing file gracefully on load (return 0 contacts, don't crash). Round-trip a few names through save then load and print what comes back.
3. **`mini_project/`** — The full contact book capstone described above, split across `contacts.h`, `contacts.c`, and `main.c`.

## How to compile & run

```bash
gcc exercises/ex1.c -o ex1 && ./ex1
gcc exercises/ex2.c -o ex2 && ./ex2

gcc exercises/mini_project/main.c exercises/mini_project/contacts.c -o contact_book
./contact_book
```

## Stretch goals

- Switch storage from a fixed array to a singly linked list, freeing every node on exit.
- Add "edit contact" and "sort contacts alphabetically" menu options.
- Support multiple phone numbers/emails per contact.
- Add case-insensitive search, or partial-name search instead of exact match.
- Replace the plain-text save format with a simple binary format using `fwrite`/`fread` on the whole struct, and compare the tradeoffs against the text format.

Congratulations on finishing all 30 days — you've gone from `printf("Hello, World")` to building a small, persistent, multi-file C application from scratch.
