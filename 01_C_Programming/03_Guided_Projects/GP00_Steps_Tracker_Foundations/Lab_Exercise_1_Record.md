# Lab Exercise 1: Steps Tracker Foundations

**Date:** 05 December 2026  
**Experiment Title:** Lab Exercise 1: Steps Tracker Foundations  
**Student Name:** Aaryan Punjani  
**Source File:** [`steps_tracker.c`](steps_tracker.c)  
**Compiler:** `gcc.EXE (MinGW-W64 x86_64-ucrt-posix-seh, built by Brecht Sanders, r3) 16.2.0` (`-std=c11 -Wall -Wextra -pedantic`)

---

## 1. Date and Experiment Title

- **Date:** 05 December 2026
- **Experiment Title:** Lab Exercise 1: Steps Tracker Foundations

---

## 2. Aim

To design, build, test, and verify a console-based **Daily Steps Tracker** application in C11 (`steps_tracker.c`) while systematically practicing:
- Setting up and verifying the GCC compiler environment in the VS Code integrated terminal.
- Understanding `#include <stdio.h>`, `int main(void)`, braces `{ }`, statement terminators `;`, and `return 0;`.
- Interpreting and resolving GCC compiler diagnostics across controlled experiments (Stages 3–6).
- Declaring and using `const int` constants, mutable `char`, `int`, and `double` variables, arithmetic expressions with explicit `(double)` casting, and formatted `printf` output.
- Extending the baseline tracker with personalization (Challenge 1) and active minutes tracking (Challenge 2).

---

## 3. Concepts Used

1. **Preprocessor Directive (`#include <stdio.h>`):** Includes standard I/O declarations (such as the `printf` prototype) required for terminal output.
2. **Program Entry Point (`int main(void)`):** Defines where execution begins; encloses statements in `{ ... }` and exits via `return 0;`.
3. **Constants (`const int`):** Stores read-only fixed targets (`step_goal`) enforced by the compiler against accidental reassignment.
4. **Variables & Data Types (`char`, `int`, `double`):**
   - `char` (`user_initial`): Stores a single character literal.
   - `int` (`current_steps`, `remaining_steps`, `active_minutes`): Stores exact whole-number counts.
   - `double` (`distance_km`, `calories_burned`, `completion_percentage`): Stores floating-point decimal values.
5. **Arithmetic & Explicit Type Casting (`(double)`):**
   - Subtraction (`step_goal - current_steps`) to compute remaining steps.
   - Casting `(double)current_steps / step_goal` to avoid integer division truncation before multiplying by `100.0`.
6. **Formatted Output & Escape Sequences (`printf`):** Uses `%c`, `%d`, `%.2f`, `%.1f`, `%%`, and `\n` to display aligned multi-line output.
7. **Compiler Diagnostics & Strict C11 Compilation:** Building with `gcc -std=c11 -Wall -Wextra -pedantic` to catch implicit declarations, syntax errors, and `const` violations.

---

## 4. Algorithm

1. **Start** program execution in `main(void)` with `#include <stdio.h>` included at the top of `steps_tracker.c`.
2. **Declare constant target:** Initialize `const int step_goal = 12000;` (baseline Stage 9 used `10000`).
3. **Initialize user and activity variables:**
   - `char user_initial = 'A';` (baseline used `'R'`)
   - `int current_steps = 7500;` (baseline used `4200`)
   - `double distance_km = 5.70;` (baseline used `3.15`)
   - `double calories_burned = 312.5;` (baseline used `168.5`)
   - `int active_minutes = 54;` (added in Challenge 2)
4. **Compute remaining steps:** Subtract `current_steps` from `step_goal` and store in `int remaining_steps = step_goal - current_steps;`.
5. **Compute completion percentage:** Cast `current_steps` to `double`, divide by `step_goal`, and multiply by `100.0`:
   `double completion_percentage = ((double)current_steps / step_goal) * 100.0;`.
6. **Display formatted report:** Print the `DAILY STEPS TRACKER` header, divider line, `User initial`, `Daily step goal`, `Current steps`, `Remaining steps`, `Distance covered` (2 decimal places), `Calories burned` (1 decimal place), `Active minutes`, and `Goal completed` (2 decimal places with `%%`).
7. **Terminate** cleanly by returning `0` from `main`.
8. **Stop.**

---

## 5. Complete C Program

Exact final contents of [`steps_tracker.c`](steps_tracker.c) (incorporating baseline Steps Tracker, Challenge 1 personalization, and Challenge 2 active minutes):

```c
#include <stdio.h>

int main(void)
{
    const int step_goal = 12000;

    char user_initial = 'A';
    int current_steps = 7500;
    double distance_km = 5.70;
    double calories_burned = 312.5;
    int active_minutes = 54;

    int remaining_steps = step_goal - current_steps;
    double completion_percentage =
        ((double)current_steps / step_goal) * 100.0;

    printf("DAILY STEPS TRACKER\n");
    printf("-------------------\n");
    printf("User initial       : %c\n", user_initial);
    printf("Daily step goal    : %d steps\n", step_goal);
    printf("Current steps      : %d steps\n", current_steps);
    printf("Remaining steps    : %d steps\n", remaining_steps);
    printf("Distance covered   : %.2f km\n", distance_km);
    printf("Calories burned    : %.1f kcal\n", calories_burned);
    printf("Active minutes     : %d mins\n", active_minutes);
    printf("Goal completed     : %.2f%%\n", completion_percentage);

    return 0;
}
```

**Compile & Run Commands (Windows PowerShell / GCC 16.2.0):**

```powershell
gcc -std=c11 -Wall -Wextra -pedantic steps_tracker.c -o steps_tracker.exe
.\steps_tracker.exe
```

---

## 6. Test Data and Observed Output

### 6.1 Environment & Early Stage Summary (Stages 1, 2, 7, 8)

| Stage | Test Description | Compile Exit Code | Run Exit Code | Observed Output |
|---|---|---|---|---|
| Stage 1 | `dir steps_tracker.c` (862 bytes) & `gcc --version` | — | `0` | `gcc.EXE (MinGW-W64 x86_64-ucrt-posix-seh, built by Brecht Sanders, r3) 16.2.0` |
| Stage 2 | First 7-line C program (`printf("Welcome to Steps Tracker!\n");`) | `0` | `0` | `Welcome to Steps Tracker!` |
| Stage 5 | Two `printf` statements (`\n` newline check) | `0` | `0` | `Welcome to Steps Tracker!` / `Track your movement every day.` |
| Stage 7 | Mutable `int current_steps`: `2500` reassigned to `4200` | `0` | `0` | `Daily step goal: 10000 steps` / `Morning steps: 2500` / `Updated steps: 4200` |
| Stage 8 | Data types & specifiers (`%c`, `%d`, `%.2f`, `%.1f`) | `0` | `0` | `User initial: R` / `Current steps: 4200` / `Distance: 3.15 km` / `Calories: 168.5 kcal` |

### 6.2 Baseline & Variation Tests (Stage 9)

#### Test 1 — Baseline Configuration
- **Input Values:** `user_initial = 'R'`, `step_goal = 10000`, `current_steps = 4200`, `distance_km = 3.15`, `calories_burned = 168.5`
- **Build & Run:** `gcc -std=c11 -Wall -Wextra -pedantic steps_tracker.c -o steps_tracker.exe` (exit code `0`, 0 warnings), `.\steps_tracker.exe` (exit code `0`)
- **Observed Output:**

```text
DAILY STEPS TRACKER
-------------------
User initial       : R
Daily step goal    : 10000 steps
Current steps      : 4200 steps
Remaining steps    : 5800 steps
Distance covered   : 3.15 km
Calories burned    : 168.5 kcal
Goal completed     : 42.00%
```

#### Test 2 — Variation A (`user_initial = 'K'`)
- **Input Change:** Changed `user_initial` from `'R'` to `'K'`; all other baseline values unchanged.
- **Build & Run:** Exit code `0` (compile & run).
- **Observed Output:**

```text
DAILY STEPS TRACKER
-------------------
User initial       : K
Daily step goal    : 10000 steps
Current steps      : 4200 steps
Remaining steps    : 5800 steps
Distance covered   : 3.15 km
Calories burned    : 168.5 kcal
Goal completed     : 42.00%
```

#### Test 3 — Variation B (`current_steps = 6500`)
- **Input Change:** Changed `current_steps` from `4200` to `6500` (`user_initial = 'R'`, `step_goal = 10000`).
- **Build & Run:** Exit code `0` (compile & run).
- **Observed Output:**

```text
DAILY STEPS TRACKER
-------------------
User initial       : R
Daily step goal    : 10000 steps
Current steps      : 6500 steps
Remaining steps    : 3500 steps
Distance covered   : 3.15 km
Calories burned    : 168.5 kcal
Goal completed     : 65.00%
```

### 6.3 Stage Diagnostics Summary (Stages 3–6)

| Stage | Fault Injected | Compiler Exit Code | Verbatim GCC Diagnostic | Fix & Verification |
|---|---|---|---|---|
| Stage 3 | Removed `#include <stdio.h>` | `1` | `steps_tracker.c:3:5: error: implicit declaration of function 'printf' [-Wimplicit-function-declaration]` (plus `[-Wbuiltin-declaration-mismatch]` warning) | Restored `#include <stdio.h>` at line 1; recompiled cleanly (exit `0`), output `Welcome to Steps Tracker!` |
| Stage 4 | Deleted closing brace `}` | `1` | `steps_tracker.c:6:5: error: expected declaration or statement at end of input` (`return 0;`) | Restored `}` at line 7; recompiled cleanly (exit `0`), output `Welcome to Steps Tracker!` |
| Stage 5 | Deleted `;` at end of line 5 | `1` | `steps_tracker.c:5:42: error: expected ';' before 'printf'` | Restored `;` on line 5; recompiled cleanly (exit `0`), both lines printed |
| Stage 6 | Added `step_goal = 12000;` after `const int step_goal = 10000;` | `1` | `steps_tracker.c:6:15: error: assignment of read-only variable 'step_goal'` | Removed reassignment; recompiled cleanly (exit `0`), output `Daily step goal: 10000 steps` |

---

## 7. Result

The **Steps Tracker Foundations** C11 program (`steps_tracker.c`) was successfully developed, compiled with zero warnings under `gcc -std=c11 -Wall -Wextra -pedantic`, and verified across all nine guided stages, diagnostic experiments (Stages 3–6), baseline and variation tests (Stage 9), and Guided Challenges 1 and 2. All predicted outputs matched the observed terminal outputs character for character, confirming correct use of `#include <stdio.h>`, `main(void)`, `const int`, `char`/`int`/`double` variables, `(double)` division casting, and formatted `printf` specifiers.

---

## 8. Evidence for Challenge 1 and Challenge 2

### 8.1 Challenge 1 — Personalize the Tracker
- **Modification Applied:** Updated `step_goal = 12000`, `user_initial = 'A'`, `current_steps = 7500`, `distance_km = 5.70`, and `calories_burned = 312.5`.
- **Expected Calculations:**
  - `remaining_steps = 12000 - 7500 = 4500 steps`
  - `completion_percentage = ((double)7500 / 12000) * 100.0 = 62.50%`
- **Build & Run:** `gcc -std=c11 -Wall -Wextra -pedantic steps_tracker.c -o steps_tracker.exe` (exit code `0`, 0 warnings), `.\steps_tracker.exe` (exit code `0`).
- **Observed Output:**

```text
DAILY STEPS TRACKER
-------------------
User initial       : A
Daily step goal    : 12000 steps
Current steps      : 7500 steps
Remaining steps    : 4500 steps
Distance covered   : 5.70 km
Calories burned    : 312.5 kcal
Goal completed     : 62.50%
```

### 8.2 Challenge 2 — Add Active Minutes
- **Modification Applied:** Declared `int active_minutes = 54;` and added `printf("Active minutes     : %d mins\n", active_minutes);` before `Goal completed`.
- **Build & Run:** `gcc -std=c11 -Wall -Wextra -pedantic steps_tracker.c -o steps_tracker.exe` (exit code `0`, 0 warnings), `.\steps_tracker.exe` (exit code `0`).
- **Observed Output:**

```text
DAILY STEPS TRACKER
-------------------
User initial       : A
Daily step goal    : 12000 steps
Current steps      : 7500 steps
Remaining steps    : 4500 steps
Distance covered   : 5.70 km
Calories burned    : 312.5 kcal
Active minutes     : 54 mins
Goal completed     : 62.50%
```

### 8.3 Supporting Evidence Screenshots

- [`evidence/compiler-check.png`](evidence/compiler-check.png) — GCC 16.2.0 version verification and `dir steps_tracker.c` check (Stage 1)
- [`evidence/first-program.png`](evidence/first-program.png) — Stage 2 first C program and Stage 5 two-line `printf` build and run
- [`evidence/diagnostics.png`](evidence/diagnostics.png) — Stages 3–6 compiler diagnostics (`stdio.h`, `}`, `;`, `const` reassignment) and clean Stage 6 recovery
- [`evidence/final-steps-tracker.png`](evidence/final-steps-tracker.png) — Final `steps_tracker.c` build and terminal execution (Challenge 1 + Challenge 2)
- [`evidence/challenge-tests.png`](evidence/challenge-tests.png) — Stage 9 baseline and variation runs (`'K'`, `6500`), Challenge 1 personalization, and Challenge 2 active minutes verification

---

## 9. Instructor Signature

| Field | Entry |
|---|---|
| **Student Name** | Aaryan Punjani |
| **Date Submitted** | 2026-12-05 |
| **Verification Status** | Completed and Verified (All Stages, Challenges 1 & 2, and Evidence Screenshots) |
| **Instructor / Faculty Name** | ______________________________ |
| **Instructor Signature** | ______________________________ |
| **Date of Sign-off** | ______________________________ |
