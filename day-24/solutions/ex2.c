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
    q->front = NULL;
    q->back = NULL;
}

void enqueue(Queue *q, int value) {
    QueueNode *node = malloc(sizeof(QueueNode));
    if (node == NULL) {
        fprintf(stderr, "malloc failed\n");
        exit(1);
    }
    node->data = value;
    node->next = NULL;

    if (q->back == NULL) {
        q->front = node;
        q->back = node;
    } else {
        q->back->next = node;
        q->back = node;
    }
}

int dequeue(Queue *q, int *out) {
    if (q->front == NULL) {
        return 0;
    }
    QueueNode *old_front = q->front;
    *out = old_front->data;
    q->front = old_front->next;
    if (q->front == NULL) {
        q->back = NULL;
    }
    free(old_front);
    return 1;
}

int main(void) {
    Queue q;
    queue_init(&q);

    enqueue(&q, 10);
    enqueue(&q, 20);
    enqueue(&q, 30);

    int value;
    while (dequeue(&q, &value)) {
        printf("%d\n", value);
    }

    return 0;
}
