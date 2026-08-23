#include <stdio.h>

#define WIDTH 8
#define HEIGHT 5
#define AREA(w, h) ((w) * (h))

int main(void) {
    printf("area = %d\n", AREA(WIDTH, HEIGHT));
    return 0;
}
