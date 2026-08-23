# C Language Tutorial

A 30-day, hands-on path through the C programming language — from `printf("Hello, World")` to linked lists, file I/O, and a final capstone project. Each day is self-contained: a short lesson, exercises to attempt on your own, and reference solutions to check yourself against once you've tried.

## Roadmap

| Day | Topic | Difficulty | Mini-project? |
|-----|-------|------------|----------------|
| 01 | Introduction to C & environment setup | Beginner | — |
| 02 | Variables and data types | Beginner | — |
| 03 | Operators and expressions | Beginner | — |
| 04 | Input & output (`printf`/`scanf`) | Beginner | ✅ Simple calculator |
| 05 | Control flow: `if` / `else` | Beginner | — |
| 06 | Control flow: `switch` | Beginner | — |
| 07 | Loops: `while` / `do-while` | Beginner | — |
| 08 | Loops: `for` | Beginner | ✅ Multiplication table generator |
| 09 | Functions basics | Beginner | — |
| 10 | Parameters, return values & recursion intro | Intermediate | ✅ Recursive factorial/Fibonacci |
| 11 | Arrays (1D) | Intermediate | — |
| 12 | Arrays (2D) & matrices | Intermediate | ✅ Matrix operations |
| 13 | Strings & `string.h` | Intermediate | — |
| 14 | Pointers basics | Intermediate | — |
| 15 | Pointers & arrays | Intermediate | ✅ Palindrome checker |
| 16 | Pointers & functions (pass by reference) | Intermediate | — |
| 17 | Dynamic memory (`malloc`/`free`) | Intermediate | — |
| 18 | Structs | Intermediate | ✅ Student record system |
| 19 | Unions & enums | Intermediate | — |
| 20 | File I/O | Intermediate | ✅ File-based notes app |
| 21 | Multi-file programs & header files | Intermediate | — |
| 22 | Preprocessor & macros | Intermediate | — |
| 23 | Linked lists | Advanced | ✅ Singly linked list |
| 24 | Stacks & queues | Advanced | ✅ Expression evaluator |
| 25 | Recursion deep dive | Advanced | — |
| 26 | Sorting algorithms | Advanced | ✅ Console sorting visualizer |
| 27 | Searching algorithms | Advanced | — |
| 28 | Bitwise operations | Advanced | — |
| 29 | Command-line arguments & error handling | Advanced | ✅ CLI tool |
| 30 | Capstone project | Advanced | ✅ Final project |

## Prerequisites

You'll need a C compiler. Pick the path for your OS:

**Windows**
- Recommended: [WSL](https://learn.microsoft.com/windows/wsl/install) (Windows Subsystem for Linux)
  ```bash
  wsl --install
  ```
  Then inside the WSL shell:
  ```bash
  sudo apt update && sudo apt install build-essential
  ```
- Alternative (native, no WSL): install [MinGW-w64](https://www.mingw-w64.org/), add its `bin` folder to your `PATH`, then verify with `gcc --version`.

**macOS**
```bash
xcode-select --install
```
This installs Apple's Command Line Tools, which include `clang` (aliased as `gcc`). If you specifically want GNU GCC instead:
```bash
brew install gcc
```

**Linux**
```bash
# Debian / Ubuntu
sudo apt update && sudo apt install build-essential

# Fedora
sudo dnf groupinstall "Development Tools"

# Arch
sudo pacman -S base-devel
```

Verify your install on any platform with:
```bash
gcc --version
```

## How to use this repo

1. Clone the repo.
2. Pick a day, e.g. `day-01/`.
3. Read that day's `README.md` for the lesson.
4. Work through the files in `exercises/` on your own.
5. Only after attempting the exercises, compare your work against `solutions/`.
6. Compile and run with:
   ```bash
   gcc your_file.c -o your_file
   ./your_file
   ```

## License

MIT — see [LICENSE](LICENSE).
