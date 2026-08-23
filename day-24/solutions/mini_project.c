#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int items[MAX_SIZE];
    int top;
} Stack;

static void stack_init(Stack *s) {
    s->top = -1;
}

static int stack_is_empty(const Stack *s) {
    return s->top == -1;
}

static int stack_push(Stack *s, int value) {
    if (s->top == MAX_SIZE - 1) {
        return 0;
    }
    s->items[++s->top] = value;
    return 1;
}

static int stack_pop(Stack *s, int *out) {
    if (stack_is_empty(s)) {
        return 0;
    }
    *out = s->items[s->top--];
    return 1;
}

static int is_operator(const char *token) {
    return strlen(token) == 1 && strchr("+-*/", token[0]) != NULL;
}

int main(void) {
    char line[256];
    Stack s;
    stack_init(&s);

    printf("Enter a postfix expression (e.g. 5 1 2 + 4 * + 3 -): ");
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 1;
    }

    int error = 0;
    char *token = strtok(line, " \n");
    while (token != NULL && !error) {
        if (is_operator(token)) {
            int b, a;
            if (!stack_pop(&s, &b) || !stack_pop(&s, &a)) {
                fprintf(stderr, "error: not enough operands for '%s'\n", token);
                error = 1;
                break;
            }

            int result;
            switch (token[0]) {
                case '+': result = a + b; break;
                case '-': result = a - b; break;
                case '*': result = a * b; break;
                case '/':
                    if (b == 0) {
                        fprintf(stderr, "error: division by zero\n");
                        error = 1;
                        goto next;
                    }
                    result = a / b;
                    break;
                default:
                    result = 0;
                    break;
            }
            stack_push(&s, result);
        } else {
            char *end;
            long num = strtol(token, &end, 10);
            if (*end != '\0') {
                fprintf(stderr, "error: invalid token '%s'\n", token);
                error = 1;
                break;
            }
            stack_push(&s, (int)num);
        }
    next:
        token = strtok(NULL, " \n");
    }

    if (!error) {
        int result;
        if (stack_pop(&s, &result) && stack_is_empty(&s)) {
            printf("result: %d\n", result);
        } else {
            fprintf(stderr, "error: malformed expression\n");
        }
    }

    return 0;
}
