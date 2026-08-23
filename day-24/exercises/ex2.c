/*
 * Exercise 2: Linked-list-backed queue
 *
 * Implement an integer queue backed by a linked list with front and
 * back pointers: queue_init, enqueue, dequeue.
 *
 * In main: enqueue several values, then dequeue them all one at a
 * time, printing each dequeued value to confirm they come back in
 * the same order they went in (FIFO order).
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct QueueNode {
    int data;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *front;
    QueueNode *back;
} Queue;

void queue_init(Queue *q) {
    (void)q;
    /* TODO: mark the queue empty */
}

void enqueue(Queue *q, int value) {
    (void)q;
    (void)value;
    /* TODO: allocate a node and add it to the back */
}

int dequeue(Queue *q, int *out) {
    (void)q;
    (void)out;
    /* TODO: remove the front node into *out, return 1 on success,
     *       0 if the queue is empty. Don't forget to reset `back`
     *       to NULL if the queue becomes empty. */
    return 0;
}

int main(void) {
    Queue q;
    queue_init(&q);

    /* TODO: enqueue a few values, e.g. 10, 20, 30 */

    /* TODO: dequeue everything and print each value to confirm FIFO order */

    return 0;
}
