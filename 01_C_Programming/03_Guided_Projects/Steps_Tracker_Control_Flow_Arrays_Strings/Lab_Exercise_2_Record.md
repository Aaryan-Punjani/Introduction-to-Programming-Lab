# Lab Exercise 2: Steps Tracker Control Flow, Arrays and Strings

**Date:** 05 December 2026  
**Experiment Title:** Lab Exercise 2: Steps Tracker Control Flow, Arrays and Strings  
**Student Name:** Aaryan Punjani  
**Source Files:** [`program_1_control_flow/steps_goal_coach.c`](program_1_control_flow/steps_goal_coach.c) and [`program_2_arrays_strings/steps_activity_log.c`](program_2_arrays_strings/steps_activity_log.c)  
**Compiler:** `gcc.EXE (MinGW-W64 x86_64-ucrt-posix-seh, built by Brecht Sanders, r3) 16.2.0` (`-std=c11 -Wall -Wextra -pedantic`)

---

## 1. Date and Experiment Title

- **Date:** 05 December 2026
- **Experiment Title:** Lab Exercise 2: Steps Tracker Control Flow, Arrays and Strings

---

## 2. Aim

To design, implement, compile, and verify two modular C11 console programs extending the Steps Tracker project:
1. **Program 1 (`steps_goal_coach.c`):** To practice input validation, `for` loops, `continue` control transfer, nested `if-else` decisions, `do-while` menu repetition, and `switch` statement dispatch while coaching a user against a daily step goal.
2. **Program 2 (`steps_activity_log.c`):** To practice safe line input (`fgets`, `strcspn`, `strlen`), 1D and 2D arrays (`daily_total[DAYS]`, `sessions[DAYS][SESSIONS]`), nested loops, running totals, floating-point division casting, and best-day/active-day analysis.

---

## 3. Concepts Used

1. **Symbolic Constants (`#define DAYS 3`, `#define SESSIONS 2`):** Centralizes array dimensions and loop bounds.
2. **Input Validation (`scanf` return check & range checks):** Prevents invalid non-numeric input or out-of-range goals/steps from corrupting calculations or dividing by zero.
3. **Iteration & Loop Control (`for`, `continue`, `do-while`):**
   - `for` loops iterate over fixed 0-based or 1-based day/session ranges.
   - `continue` skips invalid/negative day entries without modifying `total` or `valid_days`.
   - `do-while` executes the interactive coach menu at least once before testing `choice != 0`.
4. **Selection Statements (nested `if-else`, `switch-case`):** Distinguishes goal met exactly vs. exceeded vs. remaining steps, and dispatches menu options `1`, `2`, `3`, and `0`.
5. **Strings (`char name[32]`, `<string.h>`):** Uses `fgets` to retain spaces (e.g., `"Ravi Kumar"`), `strcspn(name, "\n")` to strip the trailing newline, and `strlen(name)` to reject empty names.
6. **1D and 2D Arrays (`sessions[DAYS][SESSIONS]`, `daily_total[DAYS]`):** Stores morning/evening step counts per day and aggregates each day's total in one array instead of separate scalar variables.
7. **Floating-Point Casting (`(double)total / valid_days`, `(double)total / DAYS`):** Preserves fractional precision for `%.1f` averages.

---

## 4. Algorithm

### 4.1 Program 1: Steps Goal Coach (`steps_goal_coach.c`)

1. **Start** `main(void)` and initialize `total = 0`, `valid_days = 0`, `goal_days = 0`.
2. **Read and validate daily goal:** Prompt for `goal` (`1` to `100000`). If `scanf("%d", &goal) != 1 || goal < 1 || goal > 100000`, print `Invalid goal.` and exit with status `1`.
3. **Loop for `day = 1` to `DAYS` (`3`):**
   1. Prompt for `steps`; if `scanf` fails, print `Invalid numeric input.` and return `1`.
   2. If `steps < 0 || steps > 100000`, print `Day <day> not recorded.` and `continue` to the next day without updating `total`, `valid_days`, or `goal_days`.
   3. Otherwise, add `steps` to `total` and increment `valid_days`.
   4. If `steps >= goal`, increment `goal_days`; use nested `if` to print `Day <day>: goal met exactly.` when `steps == goal` or `Day <day>: goal exceeded.` otherwise. Else print `Day <day>: <goal - steps> more steps needed.`.
4. **Menu loop (`do-while (choice != 0)`):**
   1. Display `1. Show total  2. Show average  3. Show goal days  0. Exit` and read `choice` (exit with `1` on invalid input).
   2. `switch (choice)`:
      - `case 1`: Print `Valid days: <valid_days>; total steps: <total>`.
      - `case 2`: If `valid_days > 0`, print `Average: %.1f steps` using `(double)total / valid_days`; else print `No valid day is available for an average.`.
      - `case 3`: Print `Days meeting or exceeding goal: <goal_days>`.
      - `case 0`: Print `Session complete.`.
      - `default`: Print `Choose 0, 1, 2 or 3.`.
5. **Return `0` and stop.**

### 4.2 Program 2: Steps Activity Log (`steps_activity_log.c`)

1. **Start** `main(void)` and declare `char name[32]`, `int sessions[DAYS][SESSIONS] = {{0}}`, `int daily_total[DAYS] = {0}`, `total = 0`, `best_day = 0`, `active_days = 0`.
2. **Read and validate user name:**
   1. Read a line with `fgets(name, sizeof name, stdin)`; on `NULL`, print `Name input failed.` and return `1`.
   2. Strip trailing newline with `name[strcspn(name, "\n")] = '\0';`.
   3. If `strlen(name) == 0`, print `Name cannot be empty.` and return `1`.
3. **Nested loop input (`day = 0..DAYS-1`, `session = 0..SESSIONS-1`):**
   1. Prompt for `"morning"` (`session == 0`) or `"evening"` (`session == 1`) steps for `day + 1`.
   2. Validate whole number `0` to `100000`; on invalid input, print `Enter a whole number from 0 to 100000.` and return `1`.
   3. Accumulate `daily_total[day] += sessions[day][session];`.
4. **Aggregate per-day statistics (inside outer `day` loop):**
   1. Add `daily_total[day]` to `total`.
   2. If `daily_total[day] >= 3000`, increment `active_days`.
   3. If `daily_total[day] > daily_total[best_day]`, update `best_day = day`.
5. **Print report:** Display `Activity report for <name>`, each day's total (`Day 1..3`), `Total`, `Average per day` via `(double)total / DAYS`, `Best day` (`best_day + 1`), and `Active days (>= 3000 steps)`.
6. **Return `0` and stop.**

---

## 5. Complete C Programs

### 5.1 Program 1: [`program_1_control_flow/steps_goal_coach.c`](program_1_control_flow/steps_goal_coach.c)

```c
#include <stdio.h>

#define DAYS 3

int main(void)
{
    int goal, steps, choice;
    int total = 0;
    int valid_days = 0;
    int goal_days = 0;

    printf("STEPS GOAL COACH\n");
    printf("Enter a daily goal (1 to 100000): ");
    if (scanf("%d", &goal) != 1 || goal < 1 || goal > 100000) {
        printf("Invalid goal.\n");
        return 1;
    }

    for (int day = 1; day <= DAYS; day++) {
        printf("Day %d steps (negative number skips this day): ", day);
        if (scanf("%d", &steps) != 1) {
            printf("Invalid numeric input.\n");
            return 1;
        }
        if (steps < 0 || steps > 100000) {
            printf("Day %d not recorded.\n", day);
            continue;
        }

        total += steps;
        valid_days++;

        if (steps >= goal) {
            goal_days++;
            if (steps == goal) {
                printf("Day %d: goal met exactly.\n", day);
            } else {
                printf("Day %d: goal exceeded.\n", day);
            }
        } else {
            printf("Day %d: %d more steps needed.\n", day, goal - steps);
        }
    }

    do {
        printf("\n1. Show total  2. Show average  3. Show goal days  0. Exit\n");
        printf("Choose: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid menu input.\n");
            return 1;
        }

        switch (choice) {
            case 1:
                printf("Valid days: %d; total steps: %d\n", valid_days, total);
                break;
            case 2:
                if (valid_days > 0) {
                    printf("Average: %.1f steps\n", (double)total / valid_days);
                } else {
                    printf("No valid day is available for an average.\n");
                }
                break;
            case 3:
                printf("Days meeting or exceeding goal: %d\n", goal_days);
                break;
            case 0:
                printf("Session complete.\n");
                break;
            default:
                printf("Choose 0, 1, 2 or 3.\n");
        }
    } while (choice != 0);

    return 0;
}
```

### 5.2 Program 2: [`program_2_arrays_strings/steps_activity_log.c`](program_2_arrays_strings/steps_activity_log.c)

```c
#include <stdio.h>
#include <string.h>

#define DAYS 3
#define SESSIONS 2

int main(void)
{
    char name[32];
    int sessions[DAYS][SESSIONS] = {{0}};
    int daily_total[DAYS] = {0};
    int total = 0;
    int best_day = 0;
    int active_days = 0;

    printf("STEPS TRACKER ACTIVITY LOG\n");
    printf("Enter your name (at most 31 characters): ");
    if (fgets(name, sizeof name, stdin) == NULL) {
        printf("Name input failed.\n");
        return 1;
    }
    name[strcspn(name, "\n")] = '\0';
    if (strlen(name) == 0) {
        printf("Name cannot be empty.\n");
        return 1;
    }

    for (int day = 0; day < DAYS; day++) {
        for (int session = 0; session < SESSIONS; session++) {
            printf("Day %d %s steps: ", day + 1,
                   session == 0 ? "morning" : "evening");
            if (scanf("%d", &sessions[day][session]) != 1 ||
                sessions[day][session] < 0 ||
                sessions[day][session] > 100000) {
                printf("Enter a whole number from 0 to 100000.\n");
                return 1;
            }
            daily_total[day] += sessions[day][session];
        }
        total += daily_total[day];
        if (daily_total[day] >= 3000) {
            active_days++;
        }
        if (daily_total[day] > daily_total[best_day]) {
            best_day = day;
        }
    }

    printf("\nActivity report for %s\n", name);
    for (int day = 0; day < DAYS; day++) {
        printf("Day %d: %d steps\n", day + 1, daily_total[day]);
    }
    printf("Total: %d steps\n", total);
    printf("Average per day: %.1f steps\n", (double)total / DAYS);
    printf("Best day: Day %d (%d steps)\n",
           best_day + 1, daily_total[best_day]);
    printf("Active days (>= 3000 steps): %d\n", active_days);

    return 0;
}
```

**Build & Run Commands:**

```powershell
# Program 1
cd program_1_control_flow
gcc -std=c11 -Wall -Wextra -pedantic steps_goal_coach.c -o steps_goal_coach.exe
.\steps_goal_coach.exe

# Program 2
cd ..\program_2_arrays_strings
gcc -std=c11 -Wall -Wextra -pedantic steps_activity_log.c -o steps_activity_log.exe
.\steps_activity_log.exe
```

---

## 6. Test Data and Observed Output

Both base programs compiled cleanly with exit code `0` and zero warnings.

### 6.1 Program 1 (`steps_goal_coach.c`) — Base Tests A, B, C

#### Test A (Goal `6000`; days `6000`, `4500`, `-1`; menu `1`, `2`, `0` — Exit code `0`)

```text
STEPS GOAL COACH
Enter a daily goal (1 to 100000): Day 1 steps (negative number skips this day): Day 1: goal met exactly.
Day 2 steps (negative number skips this day): Day 2: 1500 more steps needed.
Day 3 steps (negative number skips this day): Day 3 not recorded.

1. Show total  2. Show average  0. Exit
Choose: Valid days: 2; total steps: 10500

1. Show total  2. Show average  0. Exit
Choose: Average: 5250.0 steps

1. Show total  2. Show average  0. Exit
Choose: Session complete.
```

#### Test B (Goal `0` — Exit code `1`)

```text
STEPS GOAL COACH
Enter a daily goal (1 to 100000): Invalid goal.
```

#### Test C (Goal `6000`; days `-1`, `-1`, `-1`; menu `2`, `0` — Exit code `0`, no division by zero)

```text
STEPS GOAL COACH
Enter a daily goal (1 to 100000): Day 1 steps (negative number skips this day): Day 1 not recorded.
Day 2 steps (negative number skips this day): Day 2 not recorded.
Day 3 steps (negative number skips this day): Day 3 not recorded.

1. Show total  2. Show average  0. Exit
Choose: No valid day is available for an average.

1. Show total  2. Show average  0. Exit
Choose: Session complete.
```

### 6.2 Program 2 (`steps_activity_log.c`) — Base Tests A, B, C

#### Test A (`Asha`; `1000, 1500, 2000, 1000, 0, 2000` — Exit code `0`)

```text
STEPS TRACKER ACTIVITY LOG
Enter your name (at most 31 characters): Day 1 morning steps: Day 1 evening steps: Day 2 morning steps: Day 2 evening steps: Day 3 morning steps: Day 3 evening steps: 
Activity report for Asha
Day 1: 2500 steps
Day 2: 3000 steps
Day 3: 2000 steps
Total: 7500 steps
Average per day: 2500.0 steps
Best day: Day 2 (3000 steps)
```

#### Test B (`Ravi Kumar`; six zeros `0, 0, 0, 0, 0, 0` — Exit code `0`)

```text
STEPS TRACKER ACTIVITY LOG
Enter your name (at most 31 characters): Day 1 morning steps: Day 1 evening steps: Day 2 morning steps: Day 2 evening steps: Day 3 morning steps: Day 3 evening steps: 
Activity report for Ravi Kumar
Day 1: 0 steps
Day 2: 0 steps
Day 3: 0 steps
Total: 0 steps
Average per day: 0.0 steps
Best day: Day 1 (0 steps)
```

#### Test C (Blank name `\n` — Exit code `1`)

```text
STEPS TRACKER ACTIVITY LOG
Enter your name (at most 31 characters): Name cannot be empty.
```

---

## 7. Result

Both C11 programs—[`steps_goal_coach.c`](program_1_control_flow/steps_goal_coach.c) and [`steps_activity_log.c`](program_2_arrays_strings/steps_activity_log.c)—compiled with zero warnings under `gcc -std=c11 -Wall -Wextra -pedantic` (GCC 16.2.0) and passed all base tests (Tests A, B, C for each program) as well as Challenge 1 and Challenge 2. Input validation, `continue`-based day skipping, `do-while`/`switch` menu control, `fgets`/`strcspn` string handling, 1D/2D array indexing, and `(double)` floating-point averaging all behaved as expected.

---

## 8. Evidence for Challenge 1 and Challenge 2

### 8.1 Challenge 1 — Goal Achievement Count (`steps_goal_coach.c`)

- **Modification:** Added `int goal_days = 0;`, incremented `goal_days++` when `steps >= goal`, and added menu option `3` (`printf("\n1. Show total  2. Show average  3. Show goal days  0. Exit\n");` with `case 3: printf("Days meeting or exceeding goal: %d\n", goal_days);`).
- **Retest A (`6000; 6000, 4500, -1; menu 1, 2, 0` — Exit code `0`):**

```text
STEPS GOAL COACH
Enter a daily goal (1 to 100000): Day 1 steps (negative number skips this day): Day 1: goal met exactly.
Day 2 steps (negative number skips this day): Day 2: 1500 more steps needed.
Day 3 steps (negative number skips this day): Day 3 not recorded.

1. Show total  2. Show average  3. Show goal days  0. Exit
Choose: Valid days: 2; total steps: 10500

1. Show total  2. Show average  3. Show goal days  0. Exit
Choose: Average: 5250.0 steps

1. Show total  2. Show average  3. Show goal days  0. Exit
Choose: Session complete.
```

- **Challenge 1 Test (`6000; 6000, 4500, 7500; menu 1, 2, 3, 0` — Exit code `0`):**

```text
STEPS GOAL COACH
Enter a daily goal (1 to 100000): Day 1 steps (negative number skips this day): Day 1: goal met exactly.
Day 2 steps (negative number skips this day): Day 2: 1500 more steps needed.
Day 3 steps (negative number skips this day): Day 3: goal exceeded.

1. Show total  2. Show average  3. Show goal days  0. Exit
Choose: Valid days: 3; total steps: 18000

1. Show total  2. Show average  3. Show goal days  0. Exit
Choose: Average: 6000.0 steps

1. Show total  2. Show average  3. Show goal days  0. Exit
Choose: Days meeting or exceeding goal: 2

1. Show total  2. Show average  3. Show goal days  0. Exit
Choose: Session complete.
```

### 8.2 Challenge 2 — Active Day Count (`steps_activity_log.c`)

- **Modification:** Added `int active_days = 0;`, incremented `active_days++` whenever `daily_total[day] >= 3000`, and appended `printf("Active days (>= 3000 steps): %d\n", active_days);` after the best-day line.
- **Retest A (`Asha`; `1000, 1500, 2000, 1000, 0, 2000` — Exit code `0`):**

```text
STEPS TRACKER ACTIVITY LOG
Enter your name (at most 31 characters): Day 1 morning steps: Day 1 evening steps: Day 2 morning steps: Day 2 evening steps: Day 3 morning steps: Day 3 evening steps: 
Activity report for Asha
Day 1: 2500 steps
Day 2: 3000 steps
Day 3: 2000 steps
Total: 7500 steps
Average per day: 2500.0 steps
Best day: Day 2 (3000 steps)
Active days (>= 3000 steps): 1
```

- **Multi-Active-Day Test (`Aaryan`; `2000, 1500, 2500, 1000, 1200, 1000` — Exit code `0`):**

```text
STEPS TRACKER ACTIVITY LOG
Enter your name (at most 31 characters): Day 1 morning steps: Day 1 evening steps: Day 2 morning steps: Day 2 evening steps: Day 3 morning steps: Day 3 evening steps: 
Activity report for Aaryan
Day 1: 3500 steps
Day 2: 3500 steps
Day 3: 2200 steps
Total: 9200 steps
Average per day: 3066.7 steps
Best day: Day 1 (3500 steps)
Active days (>= 3000 steps): 2
```

### 8.3 Supporting Evidence Screenshots

- [`evidence/program_1_control_flow.png`](evidence/program_1_control_flow.png) — Program 1 (`steps_goal_coach.c`) clean build and Test A run
- [`evidence/program_2_arrays_strings.png`](evidence/program_2_arrays_strings.png) — Program 2 (`steps_activity_log.c`) clean build and Test A run
- [`evidence/challenges.png`](evidence/challenges.png) — Challenge 1 (`goal_days` menu option 3) and Challenge 2 (`active_days` for `Asha` and `Aaryan`) verified runs

---

## 9. Instructor Signature

| Field | Entry |
|---|---|
| **Student Name** | Aaryan Punjani |
| **Date Submitted** | 2026-12-05 |
| **Verification Status** | Completed and Verified (Programs 1 & 2, Tests A–C, Challenges 1 & 2, Evidence PNGs) |
| **Instructor / Faculty Name** | ______________________________ |
| **Instructor Signature** | ______________________________ |
| **Date of Sign-off** | ______________________________ |
