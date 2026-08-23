#include <stdio.h>

typedef struct {
    int x;
    int y;
} Point;

void movePoint(Point *p, int dx, int dy) {
    p->x += dx;
    p->y += dy;
}

int main(void) {
    Point p = {2, 3};

    printf("before: (%d, %d)\n", p.x, p.y);
    movePoint(&p, 5, -1);
    printf("after:  (%d, %d)\n", p.x, p.y);

    return 0;
}
