#include <stdio.h>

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

int stack_is_full(const Stack *s) {
    return s->top == MAX_SIZE - 1;
}

int stack_push(Stack *s, int value) {
    if (stack_is_full(s)) {
        return 0;
    }
    s->items[++s->top] = value;
    return 1;
}

int stack_pop(Stack *s, int *out) {
    if (stack_is_empty(s)) {
        return 0;
    }
    *out = s->items[s->top--];
    return 1;
}

int main(void) {
    Stack s;
    stack_init(&s);

    stack_push(&s, 10);
    stack_push(&s, 20);
    stack_push(&s, 30);

    int value;
    while (stack_pop(&s, &value)) {
        printf("%d\n", value);
    }

    return 0;
}
