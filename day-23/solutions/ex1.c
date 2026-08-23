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

Node *insert_tail(Node *head, int value) {
    Node *node = create_node(value);
    if (head == NULL) {
        return node;
    }
    Node *cur = head;
    while (cur->next != NULL) {
        cur = cur->next;
    }
    cur->next = node;
    return head;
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

int main(void) {
    Node *head = NULL;

    head = insert_head(head, 3);
    head = insert_head(head, 2);
    head = insert_head(head, 1);
    print_list(head);

    head = insert_tail(head, 4);
    print_list(head);

    free_list(head);
    return 0;
}
