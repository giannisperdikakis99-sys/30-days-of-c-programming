# Day 01: Introduction to C & Environment Setup

C is one of the oldest and most influential programming languages still in daily use. It powers operating systems, embedded devices, databases, and the runtimes of most other languages, and learning it gives you a close-up view of how computers actually execute your code. Before writing any "real" programs, you need a working toolchain and a mental model of what happens when you compile and run a C file — that's the whole focus of today.

## Learning objectives

- Understand what C is and why it's still widely used today
- Install and verify a C compiler (GCC/MinGW, Clang, or MSVC) on your machine
- Learn the compile-and-run workflow: source code -> compiler -> executable
- Write, compile, and run your first C program
- Understand the basic anatomy of a C source file (`#include`, `main`, `return`)

## Concepts

### What is C, and why learn it?

C is a compiled, statically-typed, procedural programming language created in the early 1970s. It gives you very direct control over memory and hardware, which is why operating systems (Linux, Windows kernel components), databases, and many programming language runtimes are written in it. Learning C teaches you concepts — pointers, memory layout, manual resource management — that make you a stronger programmer in any language.

### The compile-and-run workflow

Unlike interpreted languages (Python, JavaScript), C source code must be **compiled** into machine code before it can run. The typical pipeline looks like this:

1. You write source code in a `.c` file.
2. A **compiler** (GCC, Clang, or MSVC) translates that source into an executable binary.
3. You **run** the resulting executable.

If you don't already have a compiler, install one of these:

- **Windows**: [MinGW-w64](https://www.mingw-w64.org/) or [MSYS2](https://www.msys2.org/) (gives you `gcc`), or the "Desktop development with C++" workload in Visual Studio.
- **macOS**: install Xcode Command Line Tools with `xcode-select --install` (gives you `clang`, aliased as `gcc`).
- **Linux**: install `gcc` via your package manager, e.g. `sudo apt install build-essential` on Debian/Ubuntu.

Verify your installation from a terminal:

```bash
gcc --version
```

If that prints a version number, you're ready to compile.

### Your first C program

Every C program needs a `main` function — this is the entry point the operating system calls when your program starts.

```c
#include <stdio.h>

int main(void)
{
    printf("Hello, C!\n");
    return 0;
}
```

Let's break this down:

- `#include <stdio.h>` pulls in the **standard input/output library**, which declares `printf`. Without this line, the compiler doesn't know what `printf` is.
- `int main(void)` declares the `main` function. It returns an `int` (integer) and takes no arguments (`void`).
- `printf("Hello, C!\n");` prints text to the console. `\n` is an escape sequence for a newline.
- `return 0;` tells the operating system the program finished successfully. By convention, `0` means "no error."

### Compiling and running manually

Save the code above as `hello.c`, then from a terminal in the same folder:

```c
// hello.c
#include <stdio.h>

int main(void)
{
    printf("Hello, C!\n");
    return 0;
}
```

```bash
gcc hello.c -o hello
./hello
```

`gcc hello.c -o hello` compiles `hello.c` into an executable named `hello` (or `hello.exe` on Windows). `./hello` runs it.

### Comments

Comments are notes for humans that the compiler ignores. C supports two styles:

```c
// A single-line comment

/* A multi-line
   comment block */
```

## Common pitfalls

- **Forgetting `#include <stdio.h>`** before using `printf` — the compiler will error or warn about an implicit declaration.
- **Missing semicolons** at the end of statements — C requires them, unlike some other languages.
- **Confusing compiling with running** — `gcc file.c -o file` only *builds* the program; you still need `./file` (or `file.exe`) to execute it.
- **Forgetting `return 0;`** — most compilers won't error, but it's good practice to always explicitly signal success.

## Exercises

1. **ex1.c** — Write a program that prints a friendly welcome message containing your name on one line, and the message "I'm learning C!" on the next line.
2. **ex2.c** — Write a program that prints a small "identity card" using at least four separate `printf` calls: your name, a fun fact about you, today's date, and the phrase "Day 1 of learning C".

## How to compile & run

```bash
gcc exercises/ex1.c -o ex1 && ./ex1
gcc exercises/ex2.c -o ex2 && ./ex2
```
