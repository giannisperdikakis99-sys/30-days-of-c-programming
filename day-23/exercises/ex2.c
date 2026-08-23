/*
 * Exercise 2: Search and delete
 *
 * Using the same Node/list setup as ex1:
 *   1. Implement `search(head, value)` returning the found Node* or NULL.
 *   2. Implement `delete_value(head, value)` removing the first matching
 *      node and returning the (possibly new) head.
 *   3. In main, build a small list, search for a value that exists and
 *      one that doesn't, delete one value, print before/after, and
 *      free the list.
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node *create_node(int value) {
    Node *node = malloc(sizeof(Node));
    if (node == NULL) {
        fprintf(stderr, "malloc failed\n");
        exit(1);
    }
    node->data = value;
    node->next = NULL;
    return node;
}

Node *insert_head(Node *head, int value) {
    Node *node = create_node(value);
    node->next = head;
    return node;
}

void print_list(const Node *head) {
    const Node *cur = head;
    while (cur != NULL) {
        printf("%d -> ", cur->data);
        cur = cur->next;
    }
    printf("NULL\n");
}

void free_list(Node *head) {
    Node *cur = head;
    while (cur != NULL) {
        Node *next = cur->next;
        free(cur);
        cur = next;
    }
}

Node *search(Node *head, int value) {
    (void)head;
    (void)value;
    /* TODO: walk the list and return the node matching `value`, or NULL */
    return NULL;
}

Node *delete_value(Node *head, int value) {
    (void)head;
    (void)value;
    /* TODO: remove the first node matching `value`, relinking around it,
     *       and free it. Return the (possibly new) head. */
    return head;
}

int main(void) {
    Node *head = NULL;
    head = insert_head(head, 3);
    head = insert_head(head, 2);
    head = insert_head(head, 1);

    print_list(head);

    /* TODO: search for a value that exists and print whether it was found */

    /* TODO: search for a value that does not exist and print whether it was found */

    /* TODO: delete_value one element and print the list again */

    free_list(head);
    return 0;
}
