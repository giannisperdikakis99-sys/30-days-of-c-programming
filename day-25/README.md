# Day 25: Recursion deep dive

You met recursion back on Day 10 with factorial and Fibonacci. Now it's time to go deeper: understand what's actually happening on the call stack, learn to recognize and write different recursion shapes (linear, tail, tree, mutual), and figure out when recursion is the right tool versus when it will blow your stack or your performance budget. Recursion is the foundation for later topics like divide-and-conquer sorting (Day 26) and tree/graph traversal, so getting comfortable with it now pays off fast.

## Learning objectives

- Trace how each recursive call pushes a new stack frame, and explain stack overflow in those terms
- Distinguish linear, tail, and tree recursion, and identify which one a given function uses
- Convert a simple recursive function into an equivalent iterative one, and vice versa
- Use memoization to eliminate redundant recursive calls (exponential blowup)
- Recognize when recursion clarifies a solution (divide-and-conquer, tree structures) versus when it just adds overhead

## Concepts

### The call stack, made concrete

Every function call — recursive or not — pushes a stack frame containing its parameters, local variables, and a return address. Recursive calls keep pushing frames until a base case is hit, then frames pop off in reverse order as each call returns.

```c
#include <stdio.h>

int factorial(int n) {
    if (n <= 1) {              // base case
        return 1;
    }
    return n * factorial(n - 1); // recursive case
}

int main(void) {
    printf("5! = %d\n", factorial(5));
    return 0;
}
```

Calling `factorial(5)` builds up five stack frames (`n=5,4,3,2,1`) before any multiplication happens, then unwinds: `1 -> 2*1 -> 3*2 -> 4*6 -> 5*24 -> 120`. Every recursive function needs at least one base case that stops the recursion and at least one recursive case that makes measurable progress toward it (usually by shrinking the input). Skip either and you get infinite recursion, which exhausts the stack and crashes with a stack overflow.

### Linear vs. tree recursion

**Linear recursion** makes one recursive call per invocation — `factorial` above is linear. Its stack depth is proportional to `n`.

**Tree recursion** makes more than one recursive call per invocation, branching like a tree. The naive Fibonacci is the classic example:

```c
long fib(int n) {
    if (n <= 1) {
        return n;
    }
    return fib(n - 1) + fib(n - 2); // two recursive calls: branches
}
```

`fib(n)` re-solves the same subproblems many times over — `fib(2)` gets computed thousands of times inside `fib(30)`. This is O(2^n) time even though there are only `n+1` distinct subproblems. Tree recursion is easy to write and easy to make catastrophically slow.

### Tail recursion

A call is in **tail position** if it's the very last thing the function does — nothing happens with its result except returning it. `factorial` above is *not* tail-recursive because after `factorial(n - 1)` returns, we still have to multiply by `n`. Here's a tail-recursive rewrite using an accumulator to carry the running result forward:

```c
int factorial_tail(int n, int accumulator) {
    if (n <= 1) {
        return accumulator;
    }
    return factorial_tail(n - 1, n * accumulator); // tail call: nothing left to do after it
}

// call site: factorial_tail(5, 1)
```

Some languages/compilers turn tail calls into a plain jump (no new stack frame), making them run in constant stack space. **Standard C does not guarantee this.** GCC and Clang *may* perform tail-call optimization at `-O2` or higher, but you cannot rely on it, especially in debug builds. Treat tail recursion in C as a readability tool, not a performance guarantee.

### Recursion vs. iteration

Any recursive function can be rewritten iteratively using an explicit loop (and, if needed, your own stack/array to replace what the call stack was doing). Iteration avoids stack-frame overhead and stack-depth limits entirely.

```c
int factorial_iter(int n) {
    int result = 1;
    for (int i = 2; i <= n; i++) {
        result *= i;
    }
    return result;
}
```

For simple linear recursion like factorial, the iterative version is strictly better in C: same clarity, no stack risk, usually faster. Reach for recursion when the *problem itself* is recursively structured — trees, divide-and-conquer, backtracking — where an iterative version would need to manage its own explicit stack anyway, and the recursive form is dramatically clearer.

### Memoization: fixing tree recursion

When a tree-recursive function re-solves the same subproblems, cache results the first time you compute them:

```c
#include <stdio.h>

long memo[50];
int computed[50]; // 0 = not yet computed, 1 = cached

long fib_memo(int n) {
    if (n <= 1) {
        return n;
    }
    if (computed[n]) {
        return memo[n];
    }
    long result = fib_memo(n - 1) + fib_memo(n - 2);
    memo[n] = result;
    computed[n] = 1;
    return result;
}

int main(void) {
    printf("fib(40) = %ld\n", fib_memo(40)); // instant, vs. ~billions of calls unmemoized
    return 0;
}
```

This turns O(2^n) into O(n) by paying for each subproblem exactly once. The shape of the recursion doesn't change — only the number of times each branch actually does work.

### Mutual recursion

Two functions can call each other. You need a forward declaration (prototype) for at least one of them so the compiler knows its signature before it's defined:

```c
#include <stdbool.h>

bool is_even(unsigned int n); // forward declaration, needed for mutual recursion

bool is_odd(unsigned int n) {
    if (n == 0) {
        return false;
    }
    return is_even(n - 1);
}

bool is_even(unsigned int n) {
    if (n == 0) {
        return true;
    }
    return is_odd(n - 1);
}
```

This is a toy example (parity is trivially computed with `n % 2`), but the pattern — functions that hand off to each other, each shrinking the problem — shows up in real recursive-descent parsers, where e.g. `parse_expression` calls `parse_term` which calls `parse_factor` which may call back into `parse_expression` for parenthesized sub-expressions.

## Common pitfalls

- **Missing or unreachable base case.** A base case that's never hit (e.g. checking `n == 0` when `n` can skip past zero with `n -= 2` on odd input) causes infinite recursion and a stack overflow.
- **Recursive case that doesn't shrink the problem.** If the recursive call doesn't move strictly closer to the base case, you get the same infinite-recursion crash even with a technically-correct base case.
- **Assuming C optimizes tail calls for you.** Deep tail recursion can still overflow the stack in an unoptimized build. Don't rely on tail-call elimination in C the way you might in Scheme or a functional language.
- **Ignoring exponential blowup in tree recursion.** `fib(45)` unmemoized will run for a very long time. Always ask "am I resolving the same subproblem more than once?" before shipping tree-recursive code.

## Exercises

1. **`ex1.c`** — Write a recursive function `int sum_digits(int n)` that returns the sum of the decimal digits of a non-negative integer `n` (e.g. `sum_digits(1729)` → `19`). Then write an iterative version `int sum_digits_iter(int n)` and confirm both agree for several inputs.
2. **`ex2.c`** — Implement `long fib_memo(int n)` using an array-based memoization cache (as shown above, but write it yourself) and compare its call count against a naive tree-recursive `fib`. Add a global counter incremented at the top of each function to print how many calls each version makes for the same `n`.

## How to compile & run

```bash
gcc exercises/ex1.c -o ex1 && ./ex1
gcc exercises/ex2.c -o ex2 && ./ex2
```
