#include <stdio.h>

#define IS_EVEN(n) (((n) % 2) == 0)

int main(void) {
    for (int i = 1; i <= 10; i++) {
#ifdef VERBOSE
        printf("%d is %s\n", i, IS_EVEN(i) ? "even" : "odd");
#else
        if (IS_EVEN(i)) {
            printf("%d\n", i);
        }
#endif
    }

    return 0;
}
