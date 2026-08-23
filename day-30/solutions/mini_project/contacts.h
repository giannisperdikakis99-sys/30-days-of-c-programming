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
