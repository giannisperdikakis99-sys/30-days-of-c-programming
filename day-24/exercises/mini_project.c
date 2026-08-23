/*
 * Mini-project: Postfix (RPN) expression evaluator
 *
 * Read a line of space-separated postfix tokens from the user, e.g.
 *     5 1 2 + 4 * + 3 -
 * (which should evaluate to 14), using an integer stack:
 *
 *   - for each numeric token, push it
 *   - for each operator token (+ - * /), pop two operands, apply the
 *     operator, and push the result (mind the operand order for - and /)
 *   - at the end, exactly one value should remain on the stack: print it
 *
 * Handle division by zero and malformed expressions (e.g. leftover
 * values, or popping from an empty stack) with a friendly error
 * message instead of crashing.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int items[MAX_SIZE];
    int top;
} Stack;

void stack_init(Stack *s) {
    s->top = -1;
}

int stack_is_empty(const Stack *s) {
    return s->top == -1;
}

int stack_push(Stack *s, int value) {
    (void)s;
    (void)value;
    /* TODO */
    return 0;
}

int stack_pop(Stack *s, int *out) {
    (void)s;
    (void)out;
    /* TODO */
    return 0;
}

int main(void) {
    char line[256];
    Stack s;
    stack_init(&s);

    printf("Enter a postfix expression (e.g. 5 1 2 + 4 * + 3 -): ");
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 1;
    }

    /* TODO: tokenize `line` (e.g. with strtok on " \n") and, for each
     *       token, either push a number or apply an operator to the
     *       top two stack values. Then check the stack has exactly
     *       one value left and print it. */

    return 0;
}
