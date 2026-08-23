/*
 * Day 30 - Mini project: Contact Book
 *
 * Implement each function declared in contacts.h. See the comments
 * above each prototype in the header for exact behavior expected.
 */

#include <stdio.h>
#include <string.h>
#include "contacts.h"

int load_contacts(const char *filename, Contact contacts[], int max) {
    // TODO: open filename for reading; if it can't be opened, that's fine,
    // just return 0. Otherwise read up to `max` contacts (whatever text
    // format you choose in save_contacts) and return how many were loaded.
    (void)filename;
    (void)contacts;
    (void)max;
    return 0;
}

int save_contacts(const char *filename, const Contact contacts[], int count) {
    // TODO: open filename for writing and write out `count` contacts in a
    // format load_contacts() can read back. Return 1 on success, 0 on
    // failure (e.g. fopen fails).
    (void)filename;
    (void)contacts;
    (void)count;
    return 0;
}

int add_contact(Contact contacts[], int count, int max, Contact new_contact) {
    // TODO: if count < max, store new_contact at contacts[count] and
    // return count + 1. Otherwise return count unchanged (array full).
    (void)contacts;
    (void)max;
    (void)new_contact;
    return count;
}

int find_contact(const Contact contacts[], int count, const char *name) {
    // TODO: linear search for an exact name match, return its index or -1
    (void)contacts;
    (void)count;
    (void)name;
    return -1;
}

int delete_contact(Contact contacts[], int count, const char *name) {
    // TODO: find the contact by name; if found, shift every later element
    // left by one to fill the gap and return count - 1. If not found,
    // return count unchanged.
    (void)contacts;
    (void)name;
    return count;
}

void list_contacts(const Contact contacts[], int count) {
    // TODO: print every contact's name/phone/email; handle count == 0
    // with a friendly "no contacts" message
    (void)contacts;
    (void)count;
}
