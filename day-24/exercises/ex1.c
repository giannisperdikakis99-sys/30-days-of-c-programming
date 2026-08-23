/*
 * Exercise 1: Array-backed stack
 *
 * Implement an integer stack backed by a fixed-size array:
 *   stack_init, stack_is_empty, stack_is_full, stack_push, stack_pop
 *
 * In main: push several values, then pop them all off one at a time,
 * printing each popped value to confirm they come back in reverse
 * (LIFO) order.
 */

#include <stdio.h>

#define MAX_SIZE 100

typedef struct {
    int items[MAX_SIZE];
    int top;
} Stack;

void stack_init(Stack *s) {
    (void)s;
    /* TODO: mark the stack empty */
}

int stack_is_empty(const Stack *s) {
    (void)s;
    /* TODO */
    return 1;
}

int stack_is_full(const Stack *s) {
    (void)s;
    /* TODO */
    return 0;
}

int stack_push(Stack *s, int value) {
    (void)s;
    (void)value;
    /* TODO: push value, return 1 on success, 0 if full */
    return 0;
}

int stack_pop(Stack *s, int *out) {
    (void)s;
    (void)out;
    /* TODO: pop into *out, return 1 on success, 0 if empty */
    return 0;
}

int main(void) {
    Stack s;
    stack_init(&s);

    /* TODO: push a few values, e.g. 10, 20, 30 */

    /* TODO: pop everything and print each value to confirm LIFO order */

    return 0;
}
