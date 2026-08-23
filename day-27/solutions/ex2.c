#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 101

typedef struct Node {
    char *key;
    int value;
    struct Node *next;
} Node;

Node *table[TABLE_SIZE];

unsigned int hash(const char *key) {
    unsigned int h = 5381;
    while (*key) {
        h = h * 33u + (unsigned char)(*key++);
    }
    return h % TABLE_SIZE;
}

void table_insert(const char *key, int value) {
    unsigned int idx = hash(key);
    Node *node = malloc(sizeof(Node));
    node->key = malloc(strlen(key) + 1);
    strcpy(node->key, key);
    node->value = value;
    node->next = table[idx];
    table[idx] = node;
}

int table_search(const char *key, int *out_value) {
    unsigned int idx = hash(key);
    for (Node *cur = table[idx]; cur != NULL; cur = cur->next) {
        if (strcmp(cur->key, key) == 0) {
            *out_value = cur->value;
            return 1;
        }
    }
    return 0;
}

void table_free_all(void) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        Node *cur = table[i];
        while (cur != NULL) {
            Node *next = cur->next;
            free(cur->key);
            free(cur);
            cur = next;
        }
        table[i] = NULL;
    }
}

int main(void) {
    table_insert("apple", 1);
    table_insert("banana", 2);
    table_insert("cherry", 3);
    table_insert("date", 4);
    table_insert("elderberry", 5);
    table_insert("fig", 6);

    const char *queries[] = {"banana", "fig", "grape"};
    for (int i = 0; i < 3; i++) {
        int value;
        if (table_search(queries[i], &value)) {
            printf("%s -> %d\n", queries[i], value);
        } else {
            printf("%s -> not found\n", queries[i]);
        }
    }

    table_free_all();
    return 0;
}
