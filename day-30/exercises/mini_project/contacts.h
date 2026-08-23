/*
 * Day 30 - Mini project: Contact Book
 *
 * Struct and function declarations for the contact book. Implement the
 * corresponding function bodies in contacts.c.
 */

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

/* Load contacts from filename into contacts[] (capacity `max`).
 * If the file doesn't exist, this is NOT an error: return 0 loaded
 * contacts and let the program start with an empty list.
 * Returns the number of contacts loaded. */
int load_contacts(const char *filename, Contact contacts[], int max);

/* Save `count` contacts from contacts[] to filename.
 * Returns 1 on success, 0 on failure. */
int save_contacts(const char *filename, const Contact contacts[], int count);

/* Append new_contact to contacts[] if there's room (count < max).
 * Returns the new count, or the original count if the array was full. */
int add_contact(Contact contacts[], int count, int max, Contact new_contact);

/* Return the index of the first contact whose name matches `name`
 * exactly, or -1 if not found. */
int find_contact(const Contact contacts[], int count, const char *name);

/* Remove the contact whose name matches `name` exactly, shifting later
 * elements down to fill the gap. Returns the new count, or the
 * original count if no match was found. */
int delete_contact(Contact contacts[], int count, const char *name);

/* Print every contact in contacts[], one per line/block. */
void list_contacts(const Contact contacts[], int count);

#endif
