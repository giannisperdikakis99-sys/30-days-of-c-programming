/*
 * Day 27 - Exercise 2: Hash table with chaining
 *
 * 1. Implement `unsigned int hash(const char *key)` (any reasonable
 *    string hash, e.g. djb2).
 *
 * 2. Implement `void table_insert(const char *key, int value)` that
 *    allocates a Node, duplicates the key string manually (do not use
 *    strdup -- it's not standard C99), and inserts at the head of the
 *    bucket's chain.
 *
 * 3. Implement `int table_search(const char *key, int *out_value)`
 *    that walks the target bucket's chain and returns 1 with
 *    *out_value set if found, or 0 if not found.
 *
 * 4. Implement `void table_free_all(void)` to free every node and its
 *    duplicated key across all buckets.
 *
 * 5. In main(), insert at least 6 key/value pairs, look up a few
 *    (including one missing key), print the results, then free
 *    everything.
 */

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
    // TODO: implement a string hash function, mod TABLE_SIZE
    return 0;
}

void table_insert(const char *key, int value) {
    // TODO: implement chained insert
}

int table_search(const char *key, int *out_value) {
    // TODO: implement chained search
    return 0;
}

void table_free_all(void) {
    // TODO: free every node and key in every bucket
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
