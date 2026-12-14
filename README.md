# Number Guessing Game (C)

A command-line **Number Guessing Game** written in C to practice low-level programming fundamentals: loops, conditionals, functions, pseudo-random number generation, state tracking, and robust input validation.

## Features

- **Difficulty Levels** with custom ranges and guess limits:
  | Level | Range | Max Guesses |
  | :--- | :--- | :--- |
  | Easy | `1 - 50` | `10` |
  | Medium | `1 - 100` | `7` |
  | Hard | `1 - 500` | `9` |
- **Live Hints**: Tells you whether each guess is too high or too low.
- **Input Validation**: Safely rejects non-numeric input (flushing `stdin` to prevent infinite loops) and out-of-range guesses without wasting an attempt.
- **Replayable Rounds & Session Stats**: Play multiple rounds and view rounds played, rounds won, win rate, and your best attempt count at exit.

## What You Learn

- **Loops & Control Flow**: `while`, `do-while`, `for`, `continue`, and early returns.
- **Functions & Structs**: Modular design (`Difficulty`, `GameStats`, `read_int_in_range`, `play_round`, `choose_difficulty`, `print_stats`).
- **Random Numbers**: Seeding once with `srand((unsigned int)time(NULL))` and scaling with `rand() % (max - min + 1) + min`.
- **State Management**: Tracking per-round attempts and cross-round session statistics.
- **Input Validation**: Checking `scanf` return values and clearing leftover characters via `getchar()`.

## Build & Run

Using GCC (MinGW on Windows, or GCC/Clang on Linux/macOS):

```bash
gcc -Wall -Wextra -Werror guess.c -o guess.exe
./guess.exe
```

On Linux/macOS:

```bash
gcc -Wall -Wextra -Werror guess.c -o guess
./guess
```

## Example Gameplay

```text
+------------------------------------------+
|          NUMBER GUESSING GAME            |
|       Guess the secret number in C       |
+------------------------------------------+

+------------------------------------------+
|            SELECT DIFFICULTY             |
+------------------------------------------+
|  [1] Easy   | Range:   1-50  | 10 guesses |
|  [2] Medium | Range:   1-100 |  7 guesses |
|  [3] Hard   | Range:   1-500 |  9 guesses |
+------------------------------------------+
Choose difficulty (1-3): 2

--------------------------------------------
Mode: Medium | Range: 1-100 | Max Guesses: 7
--------------------------------------------
[Attempt 1/7] Your guess: 50
  -> [LOW]  Too low! Try a higher number.
[Attempt 2/7] Your guess: 75
  -> [HIGH] Too high! Try a lower number.
...
```

## Project Structure

- `guess.c` — Complete C implementation
- `README.md` — Project documentation and usage guide
- `PRESENTATION.md` — Slide deck covering design, C concepts, and architecture
- `.gitignore` — Ignores compiled binaries and editor/OS artifacts
