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
    Node *cur = head;
    while (cur != NULL) {
        if (cur->data == value) {
            return cur;
        }
        cur = cur->next;
    }
    return NULL;
}

Node *delete_value(Node *head, int value) {
    if (head == NULL) {
        return NULL;
    }

    if (head->data == value) {
        Node *new_head = head->next;
        free(head);
        return new_head;
    }

    Node *prev = head;
    Node *cur = head->next;
    while (cur != NULL) {
        if (cur->data == value) {
            prev->next = cur->next;
            free(cur);
            return head;
        }
        prev = cur;
        cur = cur->next;
    }

    return head;
}

int main(void) {
    Node *head = NULL;
    head = insert_head(head, 3);
    head = insert_head(head, 2);
    head = insert_head(head, 1);

    print_list(head);

    printf("search 2: %s\n", search(head, 2) != NULL ? "found" : "not found");
    printf("search 99: %s\n", search(head, 99) != NULL ? "found" : "not found");

    head = delete_value(head, 2);
    print_list(head);

    free_list(head);
    return 0;
}
