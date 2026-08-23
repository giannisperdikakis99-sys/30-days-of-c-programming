# Day 19: Unions & Enums

You've already met `struct` for grouping different pieces of data together under one roof. Today you'll meet two of its close relatives: `union`, which lets several members share the *same* memory instead of getting their own slice, and `enum`, which gives meaningful names to sets of integer constants. Both show up constantly in real C code — unions in device drivers, network protocols, and variant types; enums anywhere you'd otherwise be tempted to sprinkle magic numbers through your program.

## Learning objectives

- Declare and use a `union`, and explain how its members overlap in memory.
- Predict the size of a union versus the size of an equivalent struct.
- Declare and use an `enum`, including custom starting values and gaps.
- Combine a union with a "tag" field (often an enum) to build a safe tagged/variant type.
- Recognize when a union's last-written member is the only one safe to read.

## Concepts

### Unions: shared storage

A `struct` gives every member its own memory — if you add up the members, that's roughly the size of the struct (plus padding). A `union` is different: all of its members are laid out starting at the *same* address, and the union is only as big as its largest member. Writing to one member overwrites the bytes of all the others, because they're the same bytes.

```c
#include <stdio.h>

union Value {
    int i;
    float f;
    char c[4];
};

int main(void) {
    union Value v;

    v.i = 65;
    printf("as int:   %d\n", v.i);

    v.f = 3.14f;
    printf("as float: %.2f\n", v.f);
    /* v.i no longer holds 65 -- it now holds float's raw bytes reinterpreted as int */
    printf("as int (stale read): %d\n", v.i);

    printf("sizeof(union Value) = %zu\n", sizeof(union Value));
    return 0;
}
```

The key lesson: `sizeof(union Value)` is the size of its largest member (here, 4 bytes for either `int` or `float`), not the sum of all members. Once you write `v.f`, reading `v.i` no longer gives you the value you stored as an int — it reinterprets the same bytes as an int, which is almost never what you want.

### Why use a union at all?

Unions are useful when you know only *one* of several possible types will be "active" at a time, and you want to save memory rather than reserve space for all of them simultaneously. This is common in embedded systems, parsers, and any code that models "this value is either an A, or a B, or a C, but never more than one at once."

### Tagged unions: the safe pattern

Because a union doesn't remember which member you last wrote, using one safely almost always means pairing it with a separate "tag" that records which member is currently valid. An `enum` is the natural choice for the tag.

```c
#include <stdio.h>

enum ValueType { TYPE_INT, TYPE_FLOAT, TYPE_STRING };

typedef struct {
    enum ValueType type;
    union {
        int i;
        float f;
        char s[16];
    } data;
} Variant;

void print_variant(const Variant *v) {
    switch (v->type) {
        case TYPE_INT:
            printf("int: %d\n", v->data.i);
            break;
        case TYPE_FLOAT:
            printf("float: %.2f\n", v->data.f);
            break;
        case TYPE_STRING:
            printf("string: %s\n", v->data.s);
            break;
    }
}

int main(void) {
    Variant a = { .type = TYPE_INT, .data.i = 42 };
    Variant b = { .type = TYPE_FLOAT, .data.f = 2.5f };

    print_variant(&a);
    print_variant(&b);
    return 0;
}
```

This "tagged union" pattern (also called a discriminated union) is exactly how many real-world variant types work: check the tag first, then read only the member the tag says is valid.

### Enums: named integer constants

An `enum` declares a set of named integer constants. Unless you say otherwise, the first name gets 0 and each following name is one more than the last.

```c
#include <stdio.h>

enum Weekday { MON, TUE, WED, THU, FRI, SAT, SUN };

int main(void) {
    enum Weekday today = WED;
    printf("today = %d\n", today);   /* 2 */

    if (today == SAT || today == SUN) {
        printf("weekend!\n");
    } else {
        printf("weekday.\n");
    }
    return 0;
}
```

You can override the numbering, including leaving gaps:

```c
enum HttpStatus {
    STATUS_OK = 200,
    STATUS_CREATED = 201,
    STATUS_NOT_FOUND = 404,
    STATUS_SERVER_ERROR = 500
};
```

Enum constants are still plain `int`s under the hood — there's no runtime type safety stopping you from assigning an out-of-range integer to an enum variable. The benefit is entirely for the human reader (and the compiler's `-Wswitch` warning, which can flag a `switch` on an enum that forgets a case).

### `typedef` with enums and unions

Just like with structs, it's common to `typedef` an enum or union so you can use it without repeating the `enum`/`union` keyword everywhere:

```c
typedef enum { RED, GREEN, BLUE } Color;

Color c = GREEN;   /* no need to write "enum Color" */
```

## Common pitfalls

- **Reading the wrong union member.** The compiler will happily let you write `.f` and read `.i` — it will not stop you, and the result is implementation-defined reinterpretation of bytes, not a conversion.
- **Assuming a union saves you struct-sized memory for "storing multiple things."** A union stores *one* thing at a time. If you need all the values simultaneously, you need a struct.
- **Forgetting the tag.** Using a bare union without a discriminator (like an enum) to track which member is valid is a recipe for subtle bugs — nothing enforces which member was last written.
- **Treating enum values as type-safe.** `enum Weekday d = 9999;` compiles fine in C. Enums are a naming convenience, not a guarantee of valid range.

## Exercises

1. **`ex1.c`** — Define a `union` that can hold either an `int`, a `double`, or a `char`. Write and read each member in turn, printing `sizeof` the union and demonstrating that writing one member changes what you read from another.
2. **`ex2.c`** — Define an `enum Season` (`SPRING`, `SUMMER`, `FALL`, `WINTER`). Write a function that takes a `Season` and returns a string describing typical weather, using a `switch` statement. Call it for every season.

### Mini-project

There is no mini-project for Day 19.

## How to compile & run

```bash
gcc exercises/ex1.c -o ex1 && ./ex1
gcc exercises/ex2.c -o ex2 && ./ex2
```
