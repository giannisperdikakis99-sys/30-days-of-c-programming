/*
 * Day 30 - Mini project: Contact Book
 *
 * Menu-driven CLI loop. Implement the TODOs below and the functions in
 * contacts.c to get a working contact book that persists to DATA_FILE.
 *
 * Menu:
 *   1. Add a contact
 *   2. List all contacts
 *   3. Search for a contact by name
 *   4. Delete a contact by name
 *   5. Save and quit
 */

#include <stdio.h>
#include <string.h>
#include "contacts.h"

#define DATA_FILE "contacts.txt"

static void print_menu(void) {
    printf("\n--- Contact Book ---\n");
    printf("1. Add a contact\n");
    printf("2. List all contacts\n");
    printf("3. Search for a contact\n");
    printf("4. Delete a contact\n");
    printf("5. Save and quit\n");
    printf("Choice: ");
}

/* Reads a menu choice from stdin. Must gracefully handle non-numeric
 * input (return 0, an invalid-but-safe choice) without crashing, and
 * must consume the trailing newline so it doesn't confuse a later
 * fgets() call. */
static int read_menu_choice(void) {
    // TODO: read an integer choice safely (see Day 29's strtol pattern
    // or scanf("%d", ...) plus a leftover-newline fix)
    return 0;
}

/* Reads a line of input into buf (size `size`), stripping the
 * trailing newline if present. */
static void read_line(char *buf, int size) {
    // TODO: fgets into buf, then strip the trailing '\n' if present
    (void)buf;
    (void)size;
}

int main(void) {
    Contact contacts[MAX_CONTACTS];
    int count = load_contacts(DATA_FILE, contacts, MAX_CONTACTS);

    int running = 1;
    while (running) {
        print_menu();
        int choice = read_menu_choice();

        switch (choice) {
            case 1:
                // TODO: prompt for name/phone/email, build a Contact,
                // call add_contact(), update `count`
                break;
            case 2:
                list_contacts(contacts, count);
                break;
            case 3:
                // TODO: prompt for a name, call find_contact(), print
                // the result or a "not found" message
                break;
            case 4:
                // TODO: prompt for a name, call delete_contact(),
                // update `count`
                break;
            case 5:
                save_contacts(DATA_FILE, contacts, count);
                running = 0;
                break;
            default:
                printf("Invalid choice, try again.\n");
        }
    }

    return 0;
}
