#include <stdio.h>
#include <string.h>

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

void print_contact(const Contact *c) {
    printf("Name:  %s\n", c->name);
    printf("Phone: %s\n", c->phone);
    printf("Email: %s\n", c->email);
    printf("---\n");
}

int main(void) {
    Contact contacts[3];

    strcpy(contacts[0].name, "Ada Lovelace");
    strcpy(contacts[0].phone, "555-0100");
    strcpy(contacts[0].email, "ada@example.com");

    strcpy(contacts[1].name, "Grace Hopper");
    strcpy(contacts[1].phone, "555-0101");
    strcpy(contacts[1].email, "grace@example.com");

    strcpy(contacts[2].name, "Alan Turing");
    strcpy(contacts[2].phone, "555-0102");
    strcpy(contacts[2].email, "alan@example.com");

    for (int i = 0; i < 3; i++) {
        print_contact(&contacts[i]);
    }

    return 0;
}
