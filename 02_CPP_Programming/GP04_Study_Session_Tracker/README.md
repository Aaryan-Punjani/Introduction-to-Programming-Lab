# GP04: Study Session Tracker with Structs and Classes (Lab Exercise 4)

## Project Objective

Transition from a plain C++ `struct` with external helper functions to an encapsulated `class` design in standard C++ (`C++17`). Across five progressive stages and two challenge extensions, this project practices:

- Grouping fields with `struct` (`StudySession`) and understanding object initialization
- Pass-by-value vs. pass-by-reference (`StudySession` vs. `StudySession&`) and function prototypes
- Access control (`private` by default in `class` vs. `public` interface), setter validation (`0` to `180` minutes), and `const` getters
- Constructors and independent object state across multiple `StudySession` instances
- Object pointers (`->` and `(*ptr).`), dynamic allocation with `new`, and safe cleanup with `delete` and `nullptr`

## Folder Layout

```text
GP04_Study_Session_Tracker/
├── src/
│   ├── 01_study_record.cpp              # Stage 1: struct StudySession and two independent records
│   ├── 02_functions_and_scope.cpp       # Stage 2: pass-by-value vs. pass-by-reference & scope
│   ├── 03_validated_class.cpp           # Stage 3: encapsulated class with setter/getter validation
│   ├── 04_independent_objects.cpp       # Stage 4: constructor & independent morning/evening objects
│   ├── 05_pointers_and_memory.cpp       # Stage 5: pointer access (->, (*p).) and new/delete/nullptr
│   ├── challenge_1.cpp                  # Challenge 1: validated interactive morning & evening sessions
│   └── challenge_2.cpp                  # Challenge 2: validated dynamic StudySession lifecycle
├── evidence/
│   ├── 01_output.png                    # Stage 1 output screenshot
│   ├── 02_output.png                    # Stage 2 output screenshot
│   ├── 03_output.png                    # Stage 3 private-access error + validation tests screenshot
│   ├── 04_output.png                    # Stage 4 independent objects screenshot
│   ├── 05_output.png                    # Stage 5 pointers & dynamic memory screenshot
│   ├── challenge_1.png                  # Challenge 1 verification screenshot
│   └── challenge_2.png                  # Challenge 2 verification screenshot
├── workbook/
│   └── 23SU01MIS1_GP04_Student_Guided_Project_Book.docx
├── Lab_Exercise_4_Record.md
└── README.md
```

## Compiler & Environment

- **Compiler:** `g++.EXE (MinGW-W64 x86_64-ucrt-posix-seh, built by Brecht Sanders, r3) 16.2.0`
- **C++ Standard & Warning Flags:** `-std=c++17 -Wall -Wextra`

> **Note:** Compiled executables (`*.exe`, `*.out`, `*.o`, `*.obj`, `*.pdb`) are intentionally excluded from version control via the repository root [`.gitignore`](../../.gitignore). Compile each file locally from `src/` before running.

## Build & Run Commands (Per Stage)

Run each command from inside `src/`:

### Windows (PowerShell / MinGW-W64 `g++`)

```powershell
cd src
g++ -std=c++17 -Wall -Wextra 01_study_record.cpp -o 01_study_record.exe ; .\01_study_record.exe
g++ -std=c++17 -Wall -Wextra 02_functions_and_scope.cpp -o 02_functions_and_scope.exe ; .\02_functions_and_scope.exe
g++ -std=c++17 -Wall -Wextra 03_validated_class.cpp -o 03_validated_class.exe ; .\03_validated_class.exe
g++ -std=c++17 -Wall -Wextra 04_independent_objects.cpp -o 04_independent_objects.exe ; .\04_independent_objects.exe
g++ -std=c++17 -Wall -Wextra 05_pointers_and_memory.cpp -o 05_pointers_and_memory.exe ; .\05_pointers_and_memory.exe
g++ -std=c++17 -Wall -Wextra challenge_1.cpp -o challenge_1.exe ; .\challenge_1.exe
g++ -std=c++17 -Wall -Wextra challenge_2.cpp -o challenge_2.exe ; .\challenge_2.exe
```

### macOS (`clang++`)

```bash
cd src
clang++ -std=c++17 -Wall -Wextra 01_study_record.cpp -o 01_study_record && ./01_study_record
clang++ -std=c++17 -Wall -Wextra 02_functions_and_scope.cpp -o 02_functions_and_scope && ./02_functions_and_scope
clang++ -std=c++17 -Wall -Wextra 03_validated_class.cpp -o 03_validated_class && ./03_validated_class
clang++ -std=c++17 -Wall -Wextra 04_independent_objects.cpp -o 04_independent_objects && ./04_independent_objects
clang++ -std=c++17 -Wall -Wextra 05_pointers_and_memory.cpp -o 05_pointers_and_memory && ./05_pointers_and_memory
clang++ -std=c++17 -Wall -Wextra challenge_1.cpp -o challenge_1 && ./challenge_1
clang++ -std=c++17 -Wall -Wextra challenge_2.cpp -o challenge_2 && ./challenge_2
```

## Summary of Test Runs (Stages 1–5 & Challenges 1–2)

All 7 final source files compiled cleanly with exit code `0` and zero warnings under `g++ -std=c++17 -Wall -Wextra`.

| Stage / File | Test Inputs & Variations | Exit Code | Observed Output |
| --- | --- | --- | --- |
| **Stage 1** (`01_study_record.cpp`) | Base (`{"C++", 25}`) · Final (`today{"Mathematics", 40}`, `evening{"Physics", 15}`) | `0` | Base: `Subject: C++` / `Minutes: 25` · Final: `Subject: Mathematics` / `Minutes: 40` / `Evening subject: Physics` / `Evening minutes: 15` |
| **Stage 2** (`02_functions_and_scope.cpp`) | Base (`25`, `+5`) · Change 1 (`40`, `+5`) · Final (`40`, `+10`) | `0` | Base: `After copy: 25` / `After reference: 30` · Change 1: `40` / `45` · Final: `After copy: 40` / `After reference: 50` |
| **Stage 3** (`03_validated_class.cpp`) | `35`, `0`, `180` (valid) · `181`, `-4` (out of range) · `abc` (non-integer) | `0` (`1` on `abc`) | Valid: `Stored minutes: 35` / `0` / `180` · Out of range: `Duration rejected.` + `Stored minutes: 0` · Non-integer: `Input must be an integer.` |
| **Stage 4** (`04_independent_objects.cpp`) | Base (`30`, `40`) · Final (`evening.setMinutes(50)`, rejected `morning.setMinutes(-5)`) | `0` | Base: `Morning: 30` / `Evening: 40` / `Total: 70` · Final: `Morning: 30` / `Evening: 50` / `Total: 80` |
| **Stage 5** (`05_pointers_and_memory.cpp`) | Base (`local{25}`, `new StudySession{40}`) · Final (`local{35}`, `new StudySession{55}`) | `0` | Base: `Local: 25` / `Dynamic: 40` / `Same access: 40` · Final: `Local: 35` / `Dynamic: 55` / `Same access: 55` |
| **Challenge 1** (`challenge_1.cpp`) | `25 40`, `0 180` (valid) · `25 181`, `abc`, `-5 30` (invalid) | `0` / `1` | `25 40`: `Morning: 25` / `Evening: 40` / `Total: 65` · `0 180`: `0` / `180` / `180` · Invalid inputs rejected with exit `1` |
| **Challenge 2** (`challenge_2.cpp`) | `45`, `0`, `180` (valid) · `-1`, `abc` (invalid) | `0` / `1` | Valid: `Dynamic session minutes: 45` (`0`, `180`) + `Object released safely.` · Invalid: `Invalid duration. Enter an integer from 0 to 180.` (exit `1`) |

## Stage 3 Private-Access Compiler Diagnostic & Resolution

In Stage 3 (`src/03_validated_class.cpp`), `minutes` is declared inside `class StudySession` before `public:`, making it `private` by default. Temporarily adding `today.minutes = -4;` inside `main()` caused compilation to fail with exit code `1`:

```text
03_validated_class.cpp: In function 'int main()':
03_validated_class.cpp:22:11: error: 'int StudySession::minutes' is private within this context
   22 |     today.minutes = -4;
      |           ^~~~~~~
03_validated_class.cpp:4:9: note: declared private here
    4 |     int minutes{0};  // Private by default in a class.
      |         ^~~~~~~
03_validated_class.cpp:22:11: note: field 'int StudySession::minutes' can be accessed via 'int StudySession::getMinutes() const'
   22 |     today.minutes = -4;
      |           ^~~~~~~
      |           getMinutes()
```

**Resolution:** Removed direct field assignment `today.minutes = -4;` from `main()` so all updates pass through the public validated setter `today.setMinutes(entered)` and reads go through `today.getMinutes()`. Recompilation succeeded with exit code `0` and zero warnings.

## Evidence Screenshots

- [`evidence/01_output.png`](evidence/01_output.png) — Stage 1 (`01_study_record.cpp`) output
- [`evidence/02_output.png`](evidence/02_output.png) — Stage 2 (`02_functions_and_scope.cpp`) output
- [`evidence/03_output.png`](evidence/03_output.png) — Stage 3 (`03_validated_class.cpp`) private-access diagnostic and validation runs
- [`evidence/04_output.png`](evidence/04_output.png) — Stage 4 (`04_independent_objects.cpp`) independent objects output
- [`evidence/05_output.png`](evidence/05_output.png) — Stage 5 (`05_pointers_and_memory.cpp`) pointer and dynamic allocation output
- [`evidence/challenge_1.png`](evidence/challenge_1.png) — Challenge 1 (`challenge_1.cpp`) verification runs
- [`evidence/challenge_2.png`](evidence/challenge_2.png) — Challenge 2 (`challenge_2.cpp`) verification runs
