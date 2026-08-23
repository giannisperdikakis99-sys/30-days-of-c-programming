#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

static Node *insert_head(Node *head, int value) {
    Node *node = malloc(sizeof(Node));
    if (node == NULL) {
        fprintf(stderr, "malloc failed\n");
        exit(1);
    }
    node->data = value;
    node->next = head;
    return node;
}

static Node *delete_value(Node *head, int value) {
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

static int search(Node *head, int value) {
    for (Node *cur = head; cur != NULL; cur = cur->next) {
        if (cur->data == value) {
            return 1;
        }
    }
    return 0;
}

static void print_list(const Node *head) {
    if (head == NULL) {
        printf("(empty)\n");
        return;
    }
    for (const Node *cur = head; cur != NULL; cur = cur->next) {
        printf("%d -> ", cur->data);
    }
    printf("NULL\n");
}

static void free_list(Node *head) {
    Node *cur = head;
    while (cur != NULL) {
        Node *next = cur->next;
        free(cur);
        cur = next;
    }
}

static int read_int(int *out) {
    char buf[32];
    printf("value: ");
    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        return 0;
    }
    return sscanf(buf, "%d", out) == 1;
}

int main(void) {
    Node *head = NULL;
    char choice[16];
    int value;

    for (;;) {
        printf("\n(i)nsert, (d)elete, (s)earch, (p)rint, (q)uit: ");
        if (fgets(choice, sizeof(choice), stdin) == NULL) {
            break;
        }

        if (choice[0] == 'i') {
            if (read_int(&value)) {
                head = insert_head(head, value);
                printf("inserted.\n");
            }
        } else if (choice[0] == 'd') {
            if (read_int(&value)) {
                head = delete_value(head, value);
                printf("deleted (if present).\n");
            }
        } else if (choice[0] == 's') {
            if (read_int(&value)) {
                printf("%s\n", search(head, value) ? "found" : "not found");
            }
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
