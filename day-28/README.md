# Day 28: Bitwise operations

C gives you direct access to the individual bits inside an integer, which is what makes it a systems language. Bitwise operators show up in flags and permission systems, binary protocols, embedded/hardware register manipulation, hashing, and performance-critical tricks. Today you'll learn each bitwise operator precisely, build a bit-flag system, and practice a handful of classic bit-manipulation idioms.

## Learning objectives

- Use `&`, `|`, `^`, `~`, `<<`, and `>>` correctly and explain what each does at the bit level
- Set, clear, toggle, and check individual bits using bitmasks
- Build and use a flags system with named bit constants
- Explain the difference between logical and bitwise operators, and the danger of signed left/right shifts
- Apply common bit tricks: counting set bits, checking power-of-two, swapping without a temp variable

## Concepts

### The six bitwise operators

```c
#include <stdio.h>

int main(void) {
    unsigned int a = 0xC; // 12 = 0b1100
    unsigned int b = 0xA; // 10 = 0b1010

    printf("a & b  = %u\n", a & b);   // AND: 0b1000 = 8
    printf("a | b  = %u\n", a | b);   // OR:  0b1110 = 14
    printf("a ^ b  = %u\n", a ^ b);   // XOR: 0b0110 = 6
    printf("~a     = %u\n", ~a);      // NOT: flips every bit
    printf("a << 2 = %u\n", a << 2);  // shift left: 0b110000 = 48
    printf("a >> 2 = %u\n", a >> 2);  // shift right: 0b0011 = 3

    return 0;
}
```

`&` (AND), `|` (OR), and `^` (XOR) operate bit-by-bit on their two operands. `~` (NOT) flips every bit of a single operand. `<<` and `>>` shift bits left or right by a given count, filling vacated bits with 0 (for `<<`, and for `>>` on unsigned types). Note: binary literals like `0b1100` are a GCC/Clang extension, not standard C99, so the examples here use `0x` hex literals instead for portability.

**Bitwise vs. logical operators** are easy to confuse: `&` and `&&` look similar but do very different things. `&` combines bits; `&&` combines truth values and short-circuits.

```c
int x = 6;  // 0b0110
int y = 3;  // 0b0011
printf("%d\n", x & y);  // 2  (bitwise AND: 0b0010)
printf("%d\n", x && y); // 1  (logical AND: both nonzero, so true)
```

### Bitmasks: set, clear, toggle, check

A **mask** is an integer where specific bits are set to mark which positions you want to affect. `1u << n` produces a mask with only bit `n` set.

```c
#include <stdio.h>

unsigned int set_bit(unsigned int value, int n) {
    return value | (1u << n);   // OR sets bit n, leaves others unchanged
}

unsigned int clear_bit(unsigned int value, int n) {
    return value & ~(1u << n);  // AND with inverted mask clears bit n
}

unsigned int toggle_bit(unsigned int value, int n) {
    return value ^ (1u << n);   // XOR flips bit n, leaves others unchanged
}

int check_bit(unsigned int value, int n) {
    return (value >> n) & 1u;   // shift bit n to position 0, mask off the rest
}
```

### Flags: packing booleans into one integer

Bit flags let you store many independent yes/no settings in a single integer, which is compact and lets you combine or test several at once with one operation.

```c
#include <stdio.h>

#define FLAG_READ    (1u << 0) // 0001
#define FLAG_WRITE   (1u << 1) // 0010
#define FLAG_EXECUTE (1u << 2) // 0100
#define FLAG_HIDDEN  (1u << 3) // 1000

int main(void) {
    unsigned int permissions = FLAG_READ | FLAG_WRITE; // combine flags

    if (permissions & FLAG_WRITE) {
        printf("write is allowed\n");
    }

    permissions &= ~FLAG_WRITE;   // revoke write
    permissions |= FLAG_EXECUTE;  // grant execute

    printf("has read: %d\n", (permissions & FLAG_READ) != 0);
    printf("has write: %d\n", (permissions & FLAG_WRITE) != 0);
    printf("has execute: %d\n", (permissions & FLAG_EXECUTE) != 0);

    return 0;
}
```

This is the same pattern used by real APIs — POSIX `open()` flags (`O_RDONLY | O_CREAT`), etc. all combine bit flags this way.

### Common bit tricks

**Count set bits (popcount):**

```c
int count_set_bits(unsigned int n) {
    int count = 0;
    while (n) {
        count += n & 1u;
        n >>= 1;
    }
    return count;
}
```

**Check if a number is a power of two:** a power of two has exactly one bit set, so `n & (n - 1)` clears the lowest set bit — if that result is 0, only one bit was set.

```c
#include <stdbool.h>

bool is_power_of_two(unsigned int n) {
    return n != 0 && (n & (n - 1)) == 0;
}
```

**Swap two variables without a temp** (works, but a plain temp variable is clearer and just as fast — this is a curiosity, not a recommendation):

```c
void xor_swap(int *a, int *b) {
    if (a == b) return; // aliasing would zero the value otherwise
    *a ^= *b;
    *b ^= *a;
    *a ^= *b;
}
```

### The signed shift trap

Left-shifting a negative number, or right-shifting one, is fraught: `<<` on a negative signed value is undefined behavior in C, and `>>` on a negative signed value is *implementation-defined* (it may fill with 0s or with the sign bit, depending on the compiler). Always do bit manipulation on `unsigned` types to get well-defined, portable behavior.

## Common pitfalls

- **Shifting signed integers**, especially negative ones — undefined or implementation-defined behavior. Use `unsigned int`/`unsigned long` for anything you're going to shift or mask.
- **Confusing `&`/`|` with `&&`/`||`.** The bitwise versions don't short-circuit and operate on bits, not truth values; using one where you meant the other compiles fine and silently gives the wrong answer.
- **Shifting by a count >= the type's bit width** (e.g. `1u << 32` on a 32-bit `unsigned int`) is undefined behavior. Always keep the shift amount within `0` to `(bits - 1)`.
- **Forgetting operator precedence.** `&` and `|` have lower precedence than `==` and comparison operators, so `if (flags & FLAG_READ == 1)` parses as `flags & (FLAG_READ == 1)`, not what you want. Always parenthesize: `if ((flags & FLAG_READ) != 0)`.

## Exercises

1. **`ex1.c`** — Implement `unsigned int set_bit`, `clear_bit`, `toggle_bit`, and `int check_bit` (as shown above) operating on a given bit position `n`. Test each against a starting value, printing the value in binary before and after each operation (you'll need a small helper to print an unsigned int's binary representation).
2. **`ex2.c`** — Implement `int count_set_bits(unsigned int n)` and `bool is_power_of_two(unsigned int n)`. Test both against a handful of values (including 0, 1, and a few non-powers-of-two) and print the results.

## How to compile & run

```bash
gcc exercises/ex1.c -o ex1 && ./ex1
gcc exercises/ex2.c -o ex2 && ./ex2
```
