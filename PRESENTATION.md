---
marp: true
theme: default
paginate: true
---

# Number Guessing Game in C
### Low-Level Programming Practice (Project 02)

- **Language:** C (Standard Library: `<stdio.h>`, `<stdlib.h>`, `<time.h>`)
- **Compiler:** `gcc -Wall -Wextra -Werror`
- **Goal:** Build a clean, resilient CLI game while mastering core C fundamentals

---

## 1. Problem & Requirements

- Generate a secret random number within a target range
- Prompt the player for guesses and give **Too High / Too Low** hints
- Track the number of attempts per round
- Validate all user input (non-numeric & out-of-range)
- Support replayable rounds and **difficulty levels** with guess limits

---

## 2. Core C Concepts Practiced

| Concept | How It's Used in `guess.c` |
| :--- | :--- |
| **Loops** | `while (1)` for validated input, `while (attempts < max_guesses)` for rounds, `do-while` for replay |
| **Conditionals** | `if / else if / else` for hints, win/loss branching, and bounds checks |
| **Functions** | Modular helpers: `read_int_in_range`, `choose_difficulty`, `play_round`, `ask_play_again`, `print_stats` |
| **Randomness** | `srand((unsigned int)time(NULL))` seeded once; `rand() % (max - min + 1) + min` |
| **State & Structs** | `Difficulty` config table and `GameStats` (`rounds_played`, `rounds_won`, `best_attempts`) |

---

## 3. Solving the Classic `scanf` Pitfall

**Problem:**
If `scanf("%d", &value)` receives letters (e.g. `abc`), it returns `0` and leaves `abc` in `stdin` — causing an infinite loop.

**Solution (`clear_input` + `read_int_in_range`):**
1. Check `scanf("%d", &value) != 1`
2. Flush the buffer until `'\n'` or `EOF` via `getchar()`
3. Re-prompt without counting an invalid input as an attempt

---

## 4. Difficulty Design & Game State

Data-driven difficulty table (`DIFFICULTIES[]`):

| Level | Range | Max Guesses | Why It Fits |
| :--- | :--- | :--- | :--- |
| **Easy** | `1 - 50` | `10` | Comfortable binary-search margin ($\log_2 50 \approx 6$) |
| **Medium** | `1 - 100` | `7` | Exact binary-search challenge ($\log_2 100 \approx 7$) |
| **Hard** | `1 - 500` | `9` | Tight binary-search challenge ($\log_2 500 \approx 9$) |

---

## 5. Program Architecture

```text
main()
 ├── print_banner()
 ├── do {
 │     ├── choose_difficulty()  ──▶ read_int_in_range()
 │     ├── play_round(level)    ──▶ read_int_in_range()
 │     └── update GameStats
 │   } while (ask_play_again())
 └── print_stats(&stats)
```

---

## 6. Build, Run & Next Steps

```bash
gcc -Wall -Wextra -Werror guess.c -o guess.exe
./guess.exe
```

**Possible Future Extensions:**
- High-score persistence to a local file (`FILE *`)
- Custom range mode (`min` / `max` chosen by player)
- Colorized ANSI terminal output
