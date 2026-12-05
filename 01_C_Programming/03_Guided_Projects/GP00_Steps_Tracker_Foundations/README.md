# GP00: Steps Tracker Foundations

## Project Objective

Build a console-based **Daily Steps Tracker** in standard C (`C11`) to practice core C programming foundations: preprocessor headers (`#include <stdio.h>`), `main(void)` structure, constants (`const int`), mutable variables (`char`, `int`, `double`), arithmetic expressions with floating-point casting (`(double)current_steps / step_goal`), formatted terminal output (`printf`), and reading/resolving GCC compiler diagnostics.

## Compiler & Environment

- **Compiler:** `gcc.EXE (MinGW-W64 x86_64-ucrt-posix-seh, built by Brecht Sanders, r3) 16.2.0`
- **C Standard & Warning Flags:** `-std=c11 -Wall -Wextra -pedantic`

## Build & Run

### Windows (PowerShell / MinGW-W64 GCC)

```powershell
gcc -std=c11 -Wall -Wextra -pedantic steps_tracker.c -o steps_tracker.exe
.\steps_tracker.exe
```

### macOS / Linux

```bash
gcc -std=c11 -Wall -Wextra -pedantic steps_tracker.c -o steps_tracker
./steps_tracker
```

> **Note:** Compiled executables (`*.exe`, `*.out`, `*.o`, `*.obj`, `*.pdb`) are intentionally excluded from version control via the repository root [`.gitignore`](../../../.gitignore). Compile from `steps_tracker.c` locally before running.

## Completed Tests & Observed Outputs

All builds below compiled cleanly with exit code `0` and zero warnings under `gcc -std=c11 -Wall -Wextra -pedantic`.

### 1. Baseline Steps Tracker (Stage 9)

Configuration: `user_initial = 'R'`, `step_goal = 10000`, `current_steps = 4200`, `distance_km = 3.15`, `calories_burned = 168.5`.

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

### 2. Variation Tests (Stage 9)

#### Variation A: Change `user_initial` to `'K'`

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

#### Variation B: Change `current_steps` to `6500`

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

### 3. Challenge 1: Personalization

Configuration: `user_initial = 'A'`, `step_goal = 12000`, `current_steps = 7500`, `distance_km = 5.70`, `calories_burned = 312.5`.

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

### 4. Challenge 2: Active Minutes (`steps_tracker.c` Final Version)

Added `int active_minutes = 54;` and printed `Active minutes     : %d mins\n`.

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

## Compiler Diagnostics Tested & Corrected

### Stage 3 — Missing `#include <stdio.h>`

When `#include <stdio.h>` was omitted from the top of `steps_tracker.c`, GCC failed with exit code `1` and emitted:

```text
steps_tracker.c: In function 'main':
steps_tracker.c:3:5: error: implicit declaration of function 'printf' [-Wimplicit-function-declaration]
    3 |     printf("Welcome to Steps Tracker!\n");
      |     ^~~~~~
steps_tracker.c:1:1: note: include '<stdio.h>' or provide a declaration of 'printf'
  +++ |+#include <stdio.h>
    1 | int main(void)
steps_tracker.c:3:5: warning: incompatible implicit declaration of built-in function 'printf' [-Wbuiltin-declaration-mismatch]
    3 |     printf("Welcome to Steps Tracker!\n");
      |     ^~~~~~
steps_tracker.c:3:5: note: include '<stdio.h>' or provide a declaration of 'printf'
```

**Fix:** Restored `#include <stdio.h>` at line 1 so `printf` is declared from the C standard I/O header. Recompiling succeeded with exit code `0`.

### Stage 6 — Reassigning a `const` Variable (`step_goal`)

When `step_goal = 12000;` was added after `const int step_goal = 10000;`, GCC failed with exit code `1` and emitted:

```text
steps_tracker.c: In function 'main':
steps_tracker.c:6:15: error: assignment of read-only variable 'step_goal'
    6 |     step_goal = 12000;
      |               ^
```

**Fix:** Removed the invalid reassignment to the `const`-qualified variable `step_goal` (and when customizing the goal later in Challenge 1, updated the declaration initializer `const int step_goal = 12000;` directly). Recompiling succeeded with exit code `0`.

## Evidence Files

- [`evidence/compiler-check.png`](evidence/compiler-check.png) — GCC version check (`gcc --version`) and initial directory check
- [`evidence/first-program.png`](evidence/first-program.png) — First compile and execution of `steps_tracker.c`
- [`evidence/diagnostics.png`](evidence/diagnostics.png) — Compiler diagnostics captured and resolved (Stages 3–6)
- [`evidence/final-steps-tracker.png`](evidence/final-steps-tracker.png) — Complete baseline Steps Tracker compilation and output (Stage 9)
- [`evidence/challenge-tests.png`](evidence/challenge-tests.png) — Challenge 1 personalization and Challenge 2 active minutes runs
