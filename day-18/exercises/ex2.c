/*
 * Day 18 - Exercise 2
 *
 * Define a struct Point { int x; int y; }.
 * Write void movePoint(Point *p, int dx, int dy) that shifts the
 * point in place by (dx, dy), using the -> operator.
 * Call it from main() on a point, printing coordinates before and after.
 */

#include <stdio.h>

typedef struct {
    int x;
    int y;
} Point;

void movePoint(Point *p, int dx, int dy) {
    // TODO: update p->x and p->y by dx and dy
}

int main(void) {
    Point p = {2, 3};

    printf("before: (%d, %d)\n", p.x, p.y);
    // TODO: call movePoint on &p with some dx, dy
    printf("after:  (%d, %d)\n", p.x, p.y);

    return 0;
}
