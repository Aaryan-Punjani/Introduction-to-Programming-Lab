# Steps Tracker — Control Flow, Arrays, and Strings (Lab Exercise 2)

## Project Purpose

This guided project extends the foundational C Steps Tracker into two interactive console programs practicing **control flow** (`if`/`else`, `for`, `do-while`, `switch`, `continue`, input validation) and **arrays & strings** (1D and 2D arrays, `fgets`, `strcspn`, `strlen`, and summary statistics).

## Folder Layout

```text
Steps_Tracker_Control_Flow_Arrays_Strings/
├── program_1_control_flow/
│   └── steps_goal_coach.c                                      # Program 1: Goal coach with validation, loop & switch menu
├── program_2_arrays_strings/
│   └── steps_activity_log.c                                    # Program 2: 2D morning/evening log, daily totals, name input
├── evidence/
│   ├── program_1_control_flow.png                              # Program 1 Tests A, B, and C terminal evidence
│   ├── program_2_arrays_strings.png                            # Program 2 Tests A, B, and C terminal evidence
│   └── challenges.png                                          # Challenge 1 & Challenge 2 verification evidence
├── Steps_Tracker_Control_Flow_Arrays_Strings_Student_Workbook.docx
├── Lab_Exercise_2_Record.md
└── README.md
```

## Compiler & Environment

- **Compiler:** `gcc.EXE (MinGW-W64 x86_64-ucrt-posix-seh, built by Brecht Sanders, r3) 16.2.0`
- **C Standard & Warning Flags:** `-std=c11 -Wall -Wextra -pedantic`

> **Note:** Compiled executables (`*.exe`, `*.out`, `*.o`, `*.obj`, `*.pdb`) are intentionally excluded from version control via the repository root [`.gitignore`](../../../.gitignore). Compile each program locally from source before running.

## Build & Run

### Program 1: Steps Goal Coach (`program_1_control_flow/steps_goal_coach.c`)

**Windows (PowerShell / MinGW-W64 GCC):**
```powershell
cd program_1_control_flow
gcc -std=c11 -Wall -Wextra -pedantic steps_goal_coach.c -o steps_goal_coach.exe
.\steps_goal_coach.exe
```

**macOS / Linux:**
```bash
cd program_1_control_flow
gcc -std=c11 -Wall -Wextra -pedantic steps_goal_coach.c -o steps_goal_coach
./steps_goal_coach
```

### Program 2: Steps Activity Log (`program_2_arrays_strings/steps_activity_log.c`)

**Windows (PowerShell / MinGW-W64 GCC):**
```powershell
cd program_2_arrays_strings
gcc -std=c11 -Wall -Wextra -pedantic steps_activity_log.c -o steps_activity_log.exe
.\steps_activity_log.exe
```

**macOS / Linux:**
```bash
cd program_2_arrays_strings
gcc -std=c11 -Wall -Wextra -pedantic steps_activity_log.c -o steps_activity_log
./steps_activity_log
```

## Test Summary & Observed Outputs

All builds compiled cleanly with exit code `0` and zero warnings under `gcc -std=c11 -Wall -Wextra -pedantic`.

### Program 1 — Control Flow (`steps_goal_coach.c`)

| Test Case | Inputs (`stdin`) | Exit Code | Observed Output Summary |
| --- | --- | --- | --- |
| **Test A** (Base mixed days & menu) | `6000`, `6000`, `4500`, `-1`, `1`, `2`, `0` | `0` | `Day 1: goal met exactly.`, `Day 2: 1500 more steps needed.`, `Day 3 not recorded.`, `Valid days: 2; total steps: 10500`, `Average: 5250.0 steps`, `Session complete.` |
| **Test B** (Invalid goal) | `0` | `1` | `Invalid goal.` |
| **Test C** (All days skipped) | `6000`, `-1`, `-1`, `-1`, `2`, `0` | `0` | `Day 1/2/3 not recorded.`, `No valid day is available for an average.`, `Session complete.` |
| **Challenge 1 — Retest A** (With option `3. Show goal days`) | `6000`, `6000`, `4500`, `-1`, `1`, `2`, `0` | `0` | Updated menu `1. Show total  2. Show average  3. Show goal days  0. Exit`; `Valid days: 2; total steps: 10500`, `Average: 5250.0 steps`, `Session complete.` |
| **Challenge 1 — Goal Days Test** | `6000`, `6000`, `4500`, `7500`, `1`, `2`, `3`, `0` | `0` | `Day 1: goal met exactly.`, `Day 2: 1500 more steps needed.`, `Day 3: goal exceeded.`, `Valid days: 3; total steps: 18000`, `Average: 6000.0 steps`, `Days meeting or exceeding goal: 2`, `Session complete.` |

<details>
<summary>Challenge 1 Full Terminal Output (final <code>steps_goal_coach.c</code>)</summary>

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

</details>

### Program 2 — Arrays & Strings (`steps_activity_log.c`)

| Test Case | Inputs (`stdin`) | Exit Code | Observed Output Summary |
| --- | --- | --- | --- |
| **Test A** (Base log) | `Asha`, `1000 1500`, `2000 1000`, `0 2000` | `0` | `Activity report for Asha` — `Day 1: 2500 steps`, `Day 2: 3000 steps`, `Day 3: 2000 steps`, `Total: 7500 steps`, `Average per day: 2500.0 steps`, `Best day: Day 2 (3000 steps)` |
| **Test B** (Multi-word name, zero steps) | `Ravi Kumar`, `0 0`, `0 0`, `0 0` | `0` | `Activity report for Ravi Kumar` — `Day 1/2/3: 0 steps`, `Total: 0 steps`, `Average per day: 0.0 steps`, `Best day: Day 1 (0 steps)` |
| **Test C** (Empty name) | `\n` | `1` | `Name cannot be empty.` |
| **Challenge 2 — Retest A** (With active days) | `Asha`, `1000 1500`, `2000 1000`, `0 2000` | `0` | Same report as Test A plus `Active days (>= 3000 steps): 1` |
| **Challenge 2 — Multi-Active Test** | `Aaryan`, `2000 1500`, `2500 1000`, `1200 1000` | `0` | `Activity report for Aaryan` — `Day 1: 3500 steps`, `Day 2: 3500 steps`, `Day 3: 2200 steps`, `Total: 9200 steps`, `Average per day: 3066.7 steps`, `Best day: Day 1 (3500 steps)`, `Active days (>= 3000 steps): 2` |

<details>
<summary>Challenge 2 Full Terminal Output (final <code>steps_activity_log.c</code>, Multi-Active Test)</summary>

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

</details>

## Evidence Files

- [`evidence/program_1_control_flow.png`](evidence/program_1_control_flow.png) — Program 1 (`steps_goal_coach.c`) compile check and Tests A, B, and C
- [`evidence/program_2_arrays_strings.png`](evidence/program_2_arrays_strings.png) — Program 2 (`steps_activity_log.c`) compile check and Tests A, B, and C
- [`evidence/challenges.png`](evidence/challenges.png) — Challenge 1 (`3. Show goal days`) and Challenge 2 (`Active days (>= 3000 steps)`) verification runs
