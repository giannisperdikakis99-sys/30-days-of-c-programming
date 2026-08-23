#include <stdio.h>
#include <string.h>
#include "contacts.h"

static void strip_newline(char *s) {
    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\n') {
        s[len - 1] = '\0';
    }
}

/* Each contact is stored as three consecutive lines: name, phone, email. */

int load_contacts(const char *filename, Contact contacts[], int max) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return 0; // no saved data yet -- start with an empty list
    }

    int count = 0;
    while (count < max) {
        Contact c;
        if (fgets(c.name, NAME_LEN, fp) == NULL) break;
        if (fgets(c.phone, PHONE_LEN, fp) == NULL) break;
        if (fgets(c.email, EMAIL_LEN, fp) == NULL) break;

        strip_newline(c.name);
        strip_newline(c.phone);
        strip_newline(c.email);

        contacts[count] = c;
        count++;
    }

    fclose(fp);
    return count;
}

int save_contacts(const char *filename, const Contact contacts[], int count) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        return 0;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s\n%s\n%s\n", contacts[i].name, contacts[i].phone, contacts[i].email);
    }

    fclose(fp);
    return 1;
}

int add_contact(Contact contacts[], int count, int max, Contact new_contact) {
    if (count >= max) {
        return count; // full, caller should report this
    }
    contacts[count] = new_contact;
    return count + 1;
}

int find_contact(const Contact contacts[], int count, const char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int delete_contact(Contact contacts[], int count, const char *name) {
    int idx = find_contact(contacts, count, name);
    if (idx == -1) {
        return count;
    }
    for (int i = idx; i < count - 1; i++) {
        contacts[i] = contacts[i + 1];
    }
    return count - 1;
}

void list_contacts(const Contact contacts[], int count) {
    if (count == 0) {
        printf("No contacts yet.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printf("%d. %s | %s | %s\n", i + 1, contacts[i].name, contacts[i].phone, contacts[i].email);
    }
}
