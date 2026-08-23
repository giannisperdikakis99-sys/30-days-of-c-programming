/*
 * Exercise 1: Build, print, and free a linked list
 *
 * 1. Define a Node struct (int data, struct Node *next).
 * 2. Implement create_node, insert_head, insert_tail, print_list, free_list.
 * 3. In main:
 *      - build a list of a few ints using insert_head
 *      - print it
 *      - insert one more value with insert_tail
 *      - print it again
 *      - free the whole list
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node *create_node(int value) {
    (void)value;
    /* TODO: malloc a node, set data and next, return it */
    return NULL;
}

Node *insert_head(Node *head, int value) {
    (void)head;
    (void)value;
    /* TODO: create a node and make it the new head */
    return NULL;
}

Node *insert_tail(Node *head, int value) {
    (void)head;
    (void)value;
    /* TODO: create a node and attach it at the end of the list */
    return NULL;
}

void print_list(const Node *head) {
    (void)head;
    /* TODO: walk the list, printing each value, e.g. "1 -> 2 -> NULL" */
}

void free_list(Node *head) {
    (void)head;
    /* TODO: free every node in the list */
}

int main(void) {
    Node *head = NULL;

    /* TODO: build the list with insert_head, print it */

    /* TODO: insert_tail one more value, print it again */

    /* TODO: free_list before returning */

    return 0;
}
