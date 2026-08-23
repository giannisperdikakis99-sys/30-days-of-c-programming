# Day 10: Parameters, return values & recursion intro

You've been writing functions with parameters and return values since Day 09, but there's more nuance worth understanding — how return values propagate through expressions, how to design functions with a clear single responsibility, and a completely new way for a function to repeat work: by calling itself. That last idea, recursion, feels strange at first but is one of the most powerful tools in a programmer's toolkit.

## Learning objectives

- Design functions with clear parameters and return values, including multiple return points
- Use a function's return value directly in expressions and conditions
- Explain what a base case and a recursive case are, and why every recursive function needs both
- Trace through a recursive function call by hand to understand the call stack
- Write simple recursive functions (factorial, Fibonacci) and compare them to iterative equivalents

## Concepts

### Return values in expressions

A function call is itself an expression — you can use it anywhere a value is expected: in `printf`, in an `if` condition, assigned to a variable, or passed as an argument to another function.

```c
#include <stdio.h>

int max(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}

int main(void) {
    int x = 5, y = 12;

    if (max(x, y) > 10) {
        printf("The larger value (%d) exceeds 10\n", max(x, y));
    }

    int biggest = max(max(3, 9), max(7, 2)); // functions can nest
    printf("biggest = %d\n", biggest);

    return 0;
}
```

Notice `max` has two `return` statements — a function stops running the instant it hits a `return`, so only one of them executes per call.

### What is recursion?

A recursive function is one that calls itself to solve a smaller version of the same problem. Every correct recursive function needs two things:

- A **base case**: the simplest version of the problem, solved directly, with no further recursive call. This is what stops the recursion.
- A **recursive case**: where the function calls itself with an input that moves *closer* to the base case.

Without a base case (or if the recursive case never reaches it), the function calls itself forever until the program crashes with a stack overflow.

### Factorial: a first recursive function

`n!` (n factorial) is defined as `n * (n-1)!`, with `0! = 1` as the base case. That mathematical definition translates almost directly into code:

```c
#include <stdio.h>

long factorial(int n) {
    if (n <= 1) {          // base case
        return 1;
    }
    return n * factorial(n - 1); // recursive case
}

int main(void) {
    for (int i = 0; i <= 6; i++) {
        printf("%d! = %ld\n", i, factorial(i));
    }
    return 0;
}
```

Tracing `factorial(4)`: it calls `factorial(3)`, which calls `factorial(2)`, which calls `factorial(1)`, which hits the base case and returns `1`. Then each pending call multiplies as it "unwinds": `2 * 1 = 2`, then `3 * 2 = 6`, then `4 * 6 = 24`. Each call waits on the stack for the one below it to finish.

### Fibonacci: two base cases

The Fibonacci sequence (0, 1, 1, 2, 3, 5, 8, ...) is defined as `fib(n) = fib(n-1) + fib(n-2)`, with `fib(0) = 0` and `fib(1) = 1` as base cases.

```c
#include <stdio.h>

int fib(int n) {
    if (n == 0) return 0;   // base case 1
    if (n == 1) return 1;   // base case 2
    return fib(n - 1) + fib(n - 2); // recursive case
}

int main(void) {
    for (int i = 0; i < 10; i++) {
        printf("%d ", fib(i));
    }
    printf("\n");
    return 0;
}
```

This version is simple but re-computes the same values many times (`fib(5)` calls `fib(3)` twice, `fib(2)` three times, and so on) — it's a good illustration that recursion trades performance for clarity. A loop-based version avoids the repeated work.

### Recursion vs. iteration

Anything recursion can do, a loop can also do (and vice versa, for the cases we cover here) — the choice is about which is clearer for the problem at hand.

```c
long factorialIterative(int n) {
    long result = 1;
    for (int i = 2; i <= n; i++) {
        result *= i;
    }
    return result;
}
```

Recursion tends to shine on problems that are naturally defined in terms of smaller versions of themselves (factorial, tree/list traversal, divide-and-conquer algorithms) — we'll revisit it in depth on Day 25.

## Common pitfalls

- **Missing or unreachable base case**, causing infinite recursion and a stack overflow / crash.
- **Recursive case that doesn't move toward the base case** — e.g. calling `factorial(n)` again instead of `factorial(n - 1)`.
- **Using recursion where a simple loop would be clearer and faster**, especially for large inputs where recursive Fibonacci becomes extremely slow.
- **Integer overflow**: `factorial` grows fast — `factorial(13)` already overflows a 32-bit `int`, which is why the example above returns `long`.

## Exercises

1. **ex1.c** — Write a function `int gcdRecursive(int a, int b)` that computes the greatest common divisor of two positive integers recursively, using the rule `gcd(a, b) = gcd(b, a % b)` with `gcd(a, 0) = a` as the base case.
2. **ex2.c** — Write a function `int sumDigits(int n)` that recursively sums the digits of a non-negative integer (e.g. `sumDigits(1234)` returns `1+2+3+4 = 10`).

## Mini-project: recursive factorial/Fibonacci calculator

**mini_project.c** — Build a small menu-driven calculator: the user picks "factorial" or "fibonacci", enters a number `n`, and the program computes the result using a recursive function. Print a friendly error if `n` is negative (factorial/Fibonacci aren't defined for negative numbers here). As a bonus, also print how many recursive calls it took, using a counter.

## How to compile & run

```bash
gcc exercises/ex1.c -o ex1 && ./ex1
gcc exercises/ex2.c -o ex2 && ./ex2
gcc exercises/mini_project.c -o mini_project && ./mini_project
```
