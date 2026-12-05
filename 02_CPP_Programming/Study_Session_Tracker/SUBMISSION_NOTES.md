# Submission Notes — Study Session Tracker in C++ (Lab Exercise 3)

> This document supplements the original guided project [`README.md`](README.md) (which is preserved unmodified) with verification results, compiler diagnostics, conceptual explanations, and LMS submission artifact notes.

## Compiler & Build Environment

- **Compiler:** `g++.EXE (MinGW-W64 x86_64-ucrt-posix-seh, built by Brecht Sanders, r3) 16.2.0`
- **Build Command Pattern:** `g++ -std=c++17 -Wall -Wextra -pedantic <stage_file>.cpp -o <stage_exe>.exe`
- **Artifacts Policy:** Compiled binaries (`*.exe`, `*.out`, `*.o`, `*.obj`, `*.pdb`) are excluded from version control via the repository root [`.gitignore`](../../.gitignore). All nine stages in `completed/` were compiled and verified individually, and temporary executables were removed after testing.

## Summary of Completed C++ Stages (`completed/`)

| Stage | Source File | Compile Status | Verified Test Inputs & Observed Outputs |
| --- | --- | --- | --- |
| **01** | [`completed/01_first_output.cpp`](completed/01_first_output.cpp) | Exit `0` | Variation: `My C++ Session` · Final: `Study Session Tracker` |
| **02** | [`completed/02_minutes_input.cpp`](completed/02_minutes_input.cpp) | Exit `0` | `25` → `Minutes studied? You studied 25 minutes.` · `40` → `Minutes studied? You studied 40 minutes.` |
| **03** | [`completed/03_two_scopes.cpp`](completed/03_two_scopes.cpp) | Exit `0` | Reversed variation: `Evening: 40` / `Morning: 25` · Final: `Morning: 25` / `Evening: 40` |
| **04** | [`completed/04_function_above_main.cpp`](completed/04_function_above_main.cpp) | Exit `0` | `25` → `Minutes studied? Doubled: 50` · `40` → `Minutes studied? Doubled: 80` |
| **05** | [`completed/05_function_below_main.cpp`](completed/05_function_below_main.cpp) | Exit `0` (with prototype) | `25` → `Minutes studied? Doubled: 50` · `40` → `Minutes studied? Doubled: 80` |
| **06** | [`completed/06_value_and_reference.cpp`](completed/06_value_and_reference.cpp) | Exit `0` (`-Wunused-but-set-parameter` on intentional copy-only helper) | Start `25`: `Start: 25` / `After copy: 25` / `After reference: 35` · Start `40`: `Start: 40` / `After copy: 40` / `After reference: 50` |
| **07** | [`completed/07_struct_outside_main.cpp`](completed/07_struct_outside_main.cpp) | Exit `0` | Variation: `Algorithms: 45 minutes` · Final: `C++: 25 minutes` |
| **08** | [`completed/08_struct_inside_main.cpp`](completed/08_struct_inside_main.cpp) | Exit `0` | Variation: `Data Structures: 50 minutes` · Final: `C++: 25 minutes` |
| **09** | [`completed/09_complete_tracker.cpp`](completed/09_complete_tracker.cpp) | Exit `0` | `25` → `Minutes studied? C++: 25 minutes` / `C++: 35 minutes` · `40` → `Minutes studied? C++: 40 minutes` / `C++: 50 minutes` |

## Stage 05 Missing-Prototype Diagnostic & Resolution

When the function `int doubled(int minutes)` was defined below `main()` without a forward declaration above `main()`, compilation with `g++ -std=c++17 -Wall -Wextra -pedantic 05_function_below_main.cpp` failed with exit code `1` and produced:

```text
05_function_below_main.cpp: In function 'int main()':
05_function_below_main.cpp:7:33: error: 'doubled' was not declared in this scope; did you mean 'double'?
    7 |     std::cout << "Doubled: " << doubled(minutes) << "\n";
      |                                 ^~~~~~~
      |                                 double
```

**Resolution:** Restored the prototype `int doubled(int minutes);` above `main()` so the compiler knows the function's name, parameter type, and return type before encountering the call inside `main()`. Recompilation succeeded with exit code `0` and zero warnings.

## Key Conceptual Explanations

### 1. Value Parameter (`int`) vs. Reference Parameter (`int&`)

- **Pass by value (`void addTenCopy(int minutes)`):** The parameter `minutes` receives an independent copy of the caller's argument (`studied`). Modifying `minutes += 10;` changes only the local parameter inside `addTenCopy`, leaving `studied` in `main()` unchanged (`25` remains `25`; `40` remains `40`).
- **Pass by reference (`void addTenActual(int& minutes)` / `void addTen(int& minutes)`):** The reference parameter `minutes` binds directly as an alias to the caller's integer variable (`studied` in Stage 06, `today.minutes` in Stage 09). Modifying `minutes += 10;` updates the caller's original variable in place (`25` becomes `35`; `40` becomes `50`).

### 2. `struct` Defined Outside vs. Inside `main()`

- **Outside `main()` (Stages 07 and 09):** Defining `struct StudySession` at file scope makes the type name visible to all subsequent declarations and functions in the file. In Stage 09, `StudySession` must be defined before `void showSession(StudySession session);` so both the prototype and the definition below `main()` can reference the type.
- **Inside `main()` (Stage 08):** Defining `struct StudySession` inside `main()` restricts the **scope** of the type name to that block (`main()`), so external functions cannot declare parameters or return types using that local `StudySession` type. Independently of type visibility, the **lifetime** of the object `today` spans execution from its declaration inside `main()` until `main()` returns.

## Evidence & LMS Submission Artifacts (`submission/`)

- **Lab Record:** [`Lab_Exercise_3_Record.md`](Lab_Exercise_3_Record.md)
- **Stage 09 Verification Screenshot:** [`evidence/Aaryan_Punjani_09_complete_tracker_output.png`](evidence/Aaryan_Punjani_09_complete_tracker_output.png)
- **Completed Student Workbook:** [`Study_Session_Tracker_Cpp_Student_Workbook.docx`](Study_Session_Tracker_Cpp_Student_Workbook.docx)
- **LMS Submission Directory (`submission/`):**
  1. [`submission/Aaryan_Punjani_Study_Session_Tracker_Cpp_Student_Workbook.docx`](submission/Aaryan_Punjani_Study_Session_Tracker_Cpp_Student_Workbook.docx) — Completed Student Workbook
  2. [`submission/Aaryan_Punjani_Study_Session_Tracker_Cpp_Files.zip`](submission/Aaryan_Punjani_Study_Session_Tracker_Cpp_Files.zip) — Archive of the 9 completed `.cpp` source files
  3. [`submission/Aaryan_Punjani_09_complete_tracker_output.png`](submission/Aaryan_Punjani_09_complete_tracker_output.png) — Stage 09 input/output screenshot

> **Note:** `.zip` archives in `submission/` are intentionally **not** ignored by `.gitignore` so the LMS package remains backed up on GitHub, while all compiled `.exe` binaries remain excluded.
