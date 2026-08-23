# Day 24: Stacks & Queues

Stacks and queues are two of the most common ways to organize data by *access order* rather than by position: a stack gives you last-in-first-out (LIFO) access, a queue gives you first-in-first-out (FIFO) access. You already have the tool needed to build both — the linked list from Day 23 — plus you'll see an array-backed version too. These structures show up everywhere: undo history, function call stacks, breadth-first search, task scheduling, and — in today's mini-project — evaluating postfix (RPN) arithmetic expressions.

## Learning objectives

- Explain LIFO (stack) versus FIFO (queue) ordering and when each is appropriate.
- Implement a stack using both an array and a linked list.
- Implement a queue using a linked list with head and tail pointers.
- Detect and handle empty-stack/empty-queue and full-stack (array case) conditions.
- Use a stack to evaluate a postfix arithmetic expression.

## Concepts

### Stacks: LIFO

A stack supports two core operations: **push** (add to the top) and **pop** (remove from the top). Whatever was pushed most recently is the first thing popped — think of a stack of plates.

**Array-backed stack:**

```c
#include <stdio.h>

#define MAX_SIZE 100

typedef struct {
    int items[MAX_SIZE];
    int top;    /* index of the top element; -1 means empty */
} Stack;

void stack_init(Stack *s) {
    s->top = -1;
}

int stack_is_empty(const Stack *s) {
    return s->top == -1;
}

int stack_is_full(const Stack *s) {
    return s->top == MAX_SIZE - 1;
}

int stack_push(Stack *s, int value) {
    if (stack_is_full(s)) {
        return 0;    /* failure */
    }
    s->items[++s->top] = value;
    return 1;
}

int stack_pop(Stack *s, int *out) {
    if (stack_is_empty(s)) {
        return 0;    /* failure */
    }
    *out = s->items[s->top--];
    return 1;
}
```

An array-backed stack is simple and fast, but has a fixed capacity (`MAX_SIZE`). A linked-list-backed stack trades that limit for per-node allocation overhead — push and pop both become "insert/remove at the head," which you already implemented on Day 23.

```c
#include <stdlib.h>

typedef struct StackNode {
    int data;
    struct StackNode *next;
} StackNode;

StackNode *ll_push(StackNode *top, int value) {
    StackNode *node = malloc(sizeof(StackNode));
    node->data = value;
    node->next = top;
    return node;    /* new top */
}

StackNode *ll_pop(StackNode *top, int *out) {
    if (top == NULL) {
        return NULL;    /* nothing to pop */
    }
    *out = top->data;
    StackNode *new_top = top->next;
    free(top);
    return new_top;
}
```

### Queues: FIFO

A queue supports **enqueue** (add to the back) and **dequeue** (remove from the front). Whatever was enqueued first is the first thing dequeued — think of a line at a checkout counter. A linked list with both a head and a tail pointer makes both operations O(1):

```c
#include <stdlib.h>
#include <stdio.h>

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
        return 0;    /* empty */
    }
    QueueNode *old_front = q->front;
    *out = old_front->data;
    q->front = old_front->next;
    if (q->front == NULL) {
        q->back = NULL;    /* queue is now empty */
    }
    free(old_front);
    return 1;
}
```

Note the special case in both `enqueue` (first node becomes both front and back) and `dequeue` (removing the last node must reset `back` to `NULL` too), which is the most common source of queue bugs.

### Using a stack to evaluate postfix expressions

Postfix (Reverse Polish) notation puts operators *after* their operands, e.g. `3 4 +` means `3 + 4`. It's easy to evaluate with a stack: scan the expression token by token; push numbers; when you see an operator, pop two operands, apply the operator, and push the result back. At the end, the stack holds exactly one value: the answer.

```c
/* "3 4 +"      -> push 3, push 4, pop 4 & 3, push 3+4=7   -> result 7   */
/* "5 1 2 + 4 * + 3 -" -> classic RPN example                -> result 14 */
```

## Common pitfalls

- **Popping or dequeuing from an empty structure.** Always check `stack_is_empty`/`q->front == NULL` first — reading `items[-1]` or dereferencing a `NULL` front pointer is undefined behavior.
- **Forgetting to reset the queue's `back` pointer to `NULL` when the last element is dequeued.** Leaving it dangling causes the next `enqueue` to write into freed memory.
- **Off-by-one errors with the array-backed stack's `top` index.** Decide once whether `top` means "index of the top element" (empty = `-1`) or "index of the next free slot" (empty = `0`) and be consistent.
- **Operand order in postfix evaluation.** When you pop two values for a binary operator, the *first* pop is the right-hand operand and the *second* pop is the left-hand operand — `a - b` requires popping `b` first, then `a`, not the other way around.

## Exercises

1. **`ex1.c`** — Implement an array-backed integer stack (`stack_init`, `stack_push`, `stack_pop`, `stack_is_empty`, `stack_is_full`). Push a handful of values, pop them all off, and print them to confirm LIFO order.
2. **`ex2.c`** — Implement a linked-list-backed integer queue (`queue_init`, `enqueue`, `dequeue`). Enqueue a handful of values, dequeue them all, and print them to confirm FIFO order. Free any nodes that remain if the program exits early.

### Mini-project: postfix (RPN) expression evaluator

**`mini_project.c`** — Read a postfix expression from the user as a line of space-separated tokens (numbers and the operators `+ - * /`), evaluate it using an integer stack, and print the result. For example, input `5 1 2 + 4 * + 3 -` should print `14`. Handle the error cases gracefully: division by zero, and a malformed expression that doesn't leave exactly one value on the stack at the end.

## How to compile & run

```bash
gcc exercises/ex1.c -o ex1 && ./ex1
gcc exercises/ex2.c -o ex2 && ./ex2
gcc exercises/mini_project.c -o rpn_calc && ./rpn_calc
```
