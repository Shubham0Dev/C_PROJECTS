# C Projects

A collection of command-line applications built in C from scratch, focusing on structured programming, manual memory and buffer handling, input validation, and cross-platform terminal interfaces.

## Projects

| Project | Description | Key Concepts |
| :--- | :--- | :--- |
| **[Expense Tracker](./EXPENSE%20TRACKER)** *(In Progress)* | Console-based personal expense manager currently under active development—supporting validated expense entry, calendar/leap-year date checks, and formatted tabular viewing, with file persistence and summaries planned next. | `struct` arrays, modular functions, `fgets`/`sscanf` safe I/O, ASCII parsing, `EOF` handling |
| **[Student Management System](./STUDENT%20MANAGEMENT%20SYSTEM)** | Menu-driven CLI tool that persists student records (name, roll number, age) to a text file and supports searching by roll number. | File I/O (`fopen`, `fprintf`, `fscanf`), `struct` data modeling, `do-while` & `switch` control flow, linear search |
| **[Defuse Bomb Game](./DEFUSE%20BOMB%20GAME)** | Interactive terminal puzzle game where players crack a randomly generated 3-digit PIN within 10 attempts using higher/lower feedback, styled with ANSI colors and Unicode box-drawing borders. | PRNG (`srand`, `rand`, `time`), ANSI escape codes, Unicode UTF-8 box UI, Windows Console API (`<windows.h>`), input validation |
| **[Simple Calculator](./SIMPLE%20CALCULATOR)** | Cross-platform interactive CLI calculator supporting arithmetic, floating-point remainder, and exponentiation with zero-division protection. | `<math.h>` (`pow`, `fmod`, `NAN`/`isnan`), preprocessor directives (`#ifdef _WIN32`), `stderr` error reporting, input buffer clearing |

## How to Compile & Run

Navigate into any project folder and compile using `gcc` or `clang`:

```bash
cd "EXPENSE TRACKER"
gcc -Wall -Wextra maincode.c -o expense_tracker
./expense_tracker
