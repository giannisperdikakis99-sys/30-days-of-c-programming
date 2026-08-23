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

/* Reads a line of input into buf (size `size`), stripping the trailing
 * newline if present. Returns 0 on EOF/read failure, 1 on success. */
static int read_line(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return 0;
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    }
    return 1;
}

/* Reads a menu choice as a whole line and parses it, so it never
 * desyncs with later fgets() calls the way scanf("%d", ...) can. */
static int read_menu_choice(void) {
    char line[32];
    if (!read_line(line, sizeof(line))) {
        return 5; // treat EOF on stdin as "quit" so the loop can't spin forever
    }
    int choice = 0;
    if (sscanf(line, "%d", &choice) != 1) {
        return 0; // invalid choice, menu default case handles it
    }
    return choice;
}

int main(void) {
    Contact contacts[MAX_CONTACTS];
    int count = load_contacts(DATA_FILE, contacts, MAX_CONTACTS);

    int running = 1;
    while (running) {
        print_menu();
        int choice = read_menu_choice();

        switch (choice) {
            case 1: {
                Contact c;
                printf("Name: ");
                read_line(c.name, NAME_LEN);
                if (c.name[0] == '\0') {
                    printf("Name cannot be empty.\n");
                    break;
                }
                printf("Phone: ");
                read_line(c.phone, PHONE_LEN);
                printf("Email: ");
                read_line(c.email, EMAIL_LEN);

                int new_count = add_contact(contacts, count, MAX_CONTACTS, c);
                if (new_count == count) {
                    printf("Contact list is full.\n");
                } else {
                    count = new_count;
                    printf("Added.\n");
                }
                break;
            }
            case 2:
                list_contacts(contacts, count);
                break;
            case 3: {
                char name[NAME_LEN];
                printf("Name to search: ");
                read_line(name, sizeof(name));
                int idx = find_contact(contacts, count, name);
                if (idx == -1) {
                    printf("Not found.\n");
                } else {
                    printf("%s | %s | %s\n", contacts[idx].name, contacts[idx].phone, contacts[idx].email);
                }
                break;
            }
            case 4: {
                char name[NAME_LEN];
                printf("Name to delete: ");
                read_line(name, sizeof(name));
                int new_count = delete_contact(contacts, count, name);
                if (new_count == count) {
                    printf("Not found.\n");
                } else {
                    count = new_count;
                    printf("Deleted.\n");
                }
                break;
            }
            case 5:
                save_contacts(DATA_FILE, contacts, count);
                printf("Saved. Goodbye.\n");
                running = 0;
                break;
            default:
                printf("Invalid choice, try again.\n");
        }
    }

    return 0;
}
