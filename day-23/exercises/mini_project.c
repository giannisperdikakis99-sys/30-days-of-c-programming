/*
 * Mini-project: Singly linked list toolkit
 *
 * Build an interactive menu-driven program around a linked list of ints:
 *   i) insert a value
 *   d) delete a value
 *   s) search for a value
 *   p) print the list
 *   q) quit -- must free every remaining node before exiting
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node *insert_head(Node *head, int value) {
    (void)head;
    (void)value;
    /* TODO */
    return NULL;
}

Node *delete_value(Node *head, int value) {
    (void)head;
    (void)value;
    /* TODO */
    return head;
}

int search(Node *head, int value) {
    (void)head;
    (void)value;
    /* TODO: return 1 if found, 0 otherwise */
    return 0;
}

void print_list(const Node *head) {
    (void)head;
    /* TODO */
}

void free_list(Node *head) {
    (void)head;
    /* TODO */
}

int main(void) {
    Node *head = NULL;
    char choice[16];

    for (;;) {
        printf("\n(i)nsert, (d)elete, (s)earch, (p)rint, (q)uit: ");
        if (fgets(choice, sizeof(choice), stdin) == NULL) {
            break;
        }

        if (choice[0] == 'i') {
            /* TODO: read an int and insert it */
        } else if (choice[0] == 'd') {
            /* TODO: read an int and delete it */
        } else if (choice[0] == 's') {
            /* TODO: read an int and report whether it's found */
        } else if (choice[0] == 'p') {
            print_list(head);
        } else if (choice[0] == 'q') {
            break;
        } else {
            printf("unknown choice\n");
        }
    }

    free_list(head);
    return 0;
}
