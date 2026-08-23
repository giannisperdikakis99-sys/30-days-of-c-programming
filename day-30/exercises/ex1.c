/*
 * Day 30 - Exercise 1: Contact struct warm-up
 *
 * 1. Define a `Contact` struct with fields:
 *      char name[50];
 *      char phone[20];
 *      char email[50];
 *
 * 2. Implement `void print_contact(const Contact *c)` that prints the
 *    contact's fields in a readable format.
 *
 * 3. In main(), build an array of 3 sample Contact values (fill them
 *    in with strcpy or a struct literal), then print each one using
 *    print_contact().
 */

#include <stdio.h>
#include <string.h>

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
    // TODO: nothing else needed here, this struct is already complete
} Contact;

void print_contact(const Contact *c) {
    // TODO: print c->name, c->phone, c->email in a readable format
}

int main(void) {
    Contact contacts[3];

    // TODO: fill in `contacts` with 3 sample people (strcpy into each field
    // or use a struct literal), then print each with print_contact()

    for (int i = 0; i < 3; i++) {
        print_contact(&contacts[i]);
    }

    return 0;
}
