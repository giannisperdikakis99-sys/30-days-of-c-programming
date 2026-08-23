# Day 18: Structs

Real-world data usually isn't a single number or string — a student has a name, an ID, and a grade; a point has an x and a y. A `struct` lets you group related variables of different types into one custom type, so you can pass a "student" or a "point" around as a single unit instead of juggling parallel arrays or long parameter lists. Today you'll learn to define, use, and pass structs, and combine them with the pointer and array skills from the past few days to build a small record-keeping system.

## Learning objectives

- Define a `struct` type and create variables of that type
- Access and modify struct members with the `.` operator, and through pointers with `->`
- Pass structs to functions by value and by pointer, and understand the tradeoffs
- Build and manipulate an array of structs
- Combine structs, arrays, and pointers to build a small in-memory record system

## Concepts

### Defining and using a struct

A `struct` bundles named fields (members) into one type. `typedef` lets you use the struct's name directly, without writing `struct` every time.

Note that `name` is a `char` array member, so you can't assign it a new string with `=` after the struct is declared — you need `strcpy` (see Day 13), just like with any other `char` array.

```c
#include <stdio.h>
#include <string.h>

typedef struct {
    char name[50];
    int age;
    double gpa;
} Student;

int main(void) {
    Student s1;
    strcpy(s1.name, "Amara");
    s1.age = 20;
    s1.gpa = 3.8;

    printf("%s is %d years old with a GPA of %.2f\n", s1.name, s1.age, s1.gpa);
    return 0;
}
```

### Initializing structs at declaration

You can also set all the fields at once using an initializer list, in the order the fields were declared:

```c
#include <stdio.h>

typedef struct {
    int x;
    int y;
} Point;

int main(void) {
    Point origin = {0, 0};
    Point p = {3, 4};

    printf("p = (%d, %d)\n", p.x, p.y);
    printf("distance-ish: %d\n", p.x * p.x + p.y * p.y);
    return 0;
}
```

### Structs and pointers: the -> operator

When you have a *pointer* to a struct, you use `->` instead of `.` to access members — `ptr->field` is shorthand for `(*ptr).field`. This matters a lot once you start passing structs to functions by pointer.

```c
#include <stdio.h>

typedef struct {
    int x;
    int y;
} Point;

int main(void) {
    Point p = {3, 4};
    Point *ptr = &p;

    printf("(*ptr).x = %d\n", (*ptr).x); // works, but clunky
    printf("ptr->x   = %d\n", ptr->x);   // same thing, idiomatic C

    ptr->x = 100; // modifies p.x through the pointer
    printf("p.x is now %d\n", p.x);
    return 0;
}
```

### Passing structs to functions: by value vs. by pointer

Passing a struct by value copies *all* of its fields — fine for small structs, wasteful (and unable to modify the original) for large ones. Passing a pointer avoids the copy and lets the function modify the caller's struct, exactly like the pass-by-reference pattern from Day 16.

```c
#include <stdio.h>

typedef struct {
    int x;
    int y;
} Point;

// by value: gets a copy, cannot affect the caller's struct
void printPoint(Point p) {
    printf("(%d, %d)\n", p.x, p.y);
}

// by pointer: no copy, CAN modify the caller's struct
void movePoint(Point *p, int dx, int dy) {
    p->x += dx;
    p->y += dy;
}

int main(void) {
    Point p = {1, 1};
    printPoint(p);

    movePoint(&p, 5, 5);
    printPoint(p);
    return 0;
}
```

### Arrays of structs

Just like arrays of `int` or `char`, you can have an array of structs — this is the natural way to store a list of records, such as students, products, or employees.

```c
#include <stdio.h>
#include <string.h>

typedef struct {
    char name[50];
    int score;
} Player;

int main(void) {
    Player players[3];

    strcpy(players[0].name, "Ana");
    players[0].score = 90;

    strcpy(players[1].name, "Bo");
    players[1].score = 75;

    strcpy(players[2].name, "Cy");
    players[2].score = 88;

    for (int i = 0; i < 3; i++) {
        printf("%s: %d\n", players[i].name, players[i].score);
    }
    return 0;
}
```

### Nested access: array of structs + pointer to an element

You can take the address of one element of a struct array and use `->` on it, which is exactly how a "find a record" function typically works — it searches the array and returns a pointer to the matching element (or `NULL` if not found).

```c
#include <stdio.h>
#include <string.h>

typedef struct {
    char name[50];
    int score;
} Player;

Player *findPlayer(Player *players, int count, const char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(players[i].name, name) == 0) {
            return &players[i]; // address of the matching element
        }
    }
    return NULL; // not found
}

int main(void) {
    Player players[2] = {{"Ana", 90}, {"Bo", 75}};

    Player *found = findPlayer(players, 2, "Bo");
    if (found != NULL) {
        found->score += 10; // modify the real array element through the pointer
        printf("%s's new score: %d\n", found->name, found->score);
    } else {
        printf("not found\n");
    }
    return 0;
}
```

## Common pitfalls

- **Trying to assign a string with `=` after declaration** — `char` array members need `strcpy` (or `snprintf`), not `s.name = "text";`, which won't compile.
- **Using `.` on a pointer to a struct instead of `->`** — `ptr.field` is a compile error when `ptr` is a pointer; use `ptr->field` (or `(*ptr).field`).
- **Passing a large struct by value into a function that's meant to modify it** — the function only sees a copy, so changes vanish when it returns; pass a pointer instead.
- **Comparing two structs with `==`** — C does not support struct comparison with `==`; you must compare member by member (or use `memcmp` carefully, which has its own subtleties with padding bytes).

## Exercises

1. **ex1.c** — Define a `struct` (e.g. `Book` with a title, author, and year). Create a variable of that type, fill in its fields, and print them in a formatted sentence.
2. **ex2.c** — Define a `struct Point {int x, y;}` and write a function `void movePoint(Point *p, int dx, int dy)` that shifts the point by `(dx, dy)` in place. Call it on a point in `main` and print before/after coordinates.
3. **mini_project.c** — Build a small student record system: define a `Student` struct (name, id, grade), store up to 10 of them in an array, and implement functions to add a student, print all students, and search for a student by name.

## How to compile & run

```bash
gcc -Wall -Wextra -std=c99 exercises/ex1.c -o ex1 && ./ex1
gcc -Wall -Wextra -std=c99 exercises/ex2.c -o ex2 && ./ex2
gcc -Wall -Wextra -std=c99 exercises/mini_project.c -o students && ./students
```
