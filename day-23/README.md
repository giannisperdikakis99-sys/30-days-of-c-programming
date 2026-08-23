# Day 23: Linked Lists

Arrays are great when you know how much data you're storing up front, but they're expensive to grow, shrink, or splice into the middle of. A **linked list** solves that by chaining together individually allocated nodes, each pointing to the next — insertion and deletion become cheap pointer rewiring instead of shifting elements around. This is your first real "build a data structure from pointers and dynamic memory" exercise, and it's the foundation for stacks, queues, and trees later on.

## Learning objectives

- Explain how a singly linked list is structured as a chain of dynamically allocated nodes.
- Implement insertion at the head, at the tail, and after a given node.
- Implement deletion of a node by value, correctly relinking its neighbors.
- Traverse and print a list, and search it for a value.
- Correctly free every node in a list to avoid memory leaks.

## Concepts

### The node

A linked list is built from **nodes** — small structs that hold a value and a pointer to the next node. The list itself is usually represented by a pointer to its first node, the **head**. An empty list is simply a `NULL` head pointer.

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;
```

Notice `struct Node` refers to itself inside its own definition (via a pointer) — this is legal in C because pointers have a fixed size regardless of what they point to, so the compiler doesn't need to know the full size of `struct Node` to create a pointer field for it.

### Creating a node

```c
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
```

### Inserting at the head

Inserting at the head is O(1): make the new node's `next` point at the current head, then make the new node the head.

```c
Node *insert_head(Node *head, int value) {
    Node *node = create_node(value);
    node->next = head;
    return node;    /* new head */
}
```

### Inserting at the tail

Inserting at the tail means walking to the end of the list first (O(n) for a singly linked list without a tail pointer), then attaching the new node.

```c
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
```

### Traversing and printing

```c
void print_list(const Node *head) {
    const Node *cur = head;
    while (cur != NULL) {
        printf("%d -> ", cur->data);
        cur = cur->next;
    }
    printf("NULL\n");
}
```

### Searching

```c
Node *find(Node *head, int value) {
    Node *cur = head;
    while (cur != NULL) {
        if (cur->data == value) {
            return cur;
        }
        cur = cur->next;
    }
    return NULL;    /* not found */
}
```

### Deleting a node by value

Deletion needs to handle two cases: removing the head (just move the head pointer forward) and removing any other node (link the previous node's `next` around the one being removed). Either way, `free` the removed node once it's unlinked.

```c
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

    return head;    /* value not found; list unchanged */
}
```

### Freeing the whole list

Every node you `malloc`, you must eventually `free`. Freeing a list means walking it and freeing each node — but you have to save the `next` pointer *before* freeing the current node, since you can't safely read `cur->next` after `cur` has been freed.

```c
void free_list(Node *head) {
    Node *cur = head;
    while (cur != NULL) {
        Node *next = cur->next;
        free(cur);
        cur = next;
    }
}
```

## Common pitfalls

- **Losing the head pointer.** If you overwrite your only reference to the first node before saving a copy of it, you leak the rest of the list and can never free or traverse it again.
- **Reading `cur->next` after freeing `cur`.** Always save the next pointer first, as shown in `free_list` above.
- **Forgetting to update the previous node's `next` when deleting**, which leaves the list broken (either skipping a node or creating a cycle back to freed memory).
- **Not checking `malloc`'s return value.** A `NULL` return means allocation failed; dereferencing it is undefined behavior.
- **Memory leaks from an incomplete `free_list`.** Every successful `malloc` needs exactly one matching `free` — running the program under a leak checker (like `valgrind` on Linux) is a great habit to build now.

## Exercises

1. **`ex1.c`** — Build a singly linked list of integers by inserting at the head, print it, then insert a new value at the tail and print it again. Free the whole list before exiting.
2. **`ex2.c`** — Given a linked list of integers, write a `search` function that returns whether a value is present, and a `delete_value` function that removes the first node matching a given value. Demonstrate both, and free the list before exiting.

### Mini-project: singly linked list toolkit

**`mini_project.c`** — Build a small interactive program around a singly linked list of integers, offering:

- **Insert** a value (at the head or tail — your choice of interface).
- **Delete** a value.
- **Search** for a value and report whether it was found.
- **Print** the whole list.
- **Quit**, which must free every remaining node before the program exits.

Use a menu loop similar to Day 20's notes app. Make sure there are no memory leaks: everything you `malloc` must be `free`d, including on exit.

## How to compile & run

```bash
gcc exercises/ex1.c -o ex1 && ./ex1
gcc exercises/ex2.c -o ex2 && ./ex2
gcc exercises/mini_project.c -o linked_list_app && ./linked_list_app
```
