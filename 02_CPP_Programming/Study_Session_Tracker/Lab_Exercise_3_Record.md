# Lab Exercise 3: Study Session Tracker in C++

**Date:** 05 December 2026  
**Experiment Title:** Lab Exercise 3: Study Session Tracker in C++  
**Student Name:** Aaryan Punjani  
**Source Directory:** [`completed/`](completed/) (`01_first_output.cpp` – `09_complete_tracker.cpp`)  
**Compiler:** `g++.EXE (MinGW-W64 x86_64-ucrt-posix-seh, built by Brecht Sanders, r3) 16.2.0` (`-std=c++17 -Wall -Wextra -pedantic`)

---

## 1. Date and Experiment Title

- **Date:** 05 December 2026
- **Experiment Title:** Lab Exercise 3: Study Session Tracker in C++

---

## 2. Aim

To build a C++17 **Study Session Tracker** incrementally across nine standalone runnable stages (`01_first_output.cpp` through `09_complete_tracker.cpp`), covering standard console I/O (`std::cout`, `std::cin`), namespaces and the scope resolution operator (`::`), functions defined above and below `main()`, pass-by-value vs. pass-by-reference (`int` vs. `int&`), `struct` scope outside vs. inside `main()`, and assembling a complete `StudySession` tracker.

---

## 3. Concepts Used

1. **Standard Input/Output (`<iostream>`, `std::cout`, `std::cin`):** Writing formatted text via insertion (`<<`) and reading integer input via extraction (`>>`) with brace initialization (`int minutes{0};`).
2. **Namespaces & Scope Resolution (`::`):** Using `std::` and custom namespaces (`Morning::minutes`, `Evening::minutes`) to keep identically named variables isolated.
3. **Functions & Prototypes:** Defining helper functions above `main()` vs. declaring a forward prototype (`int doubled(int minutes);`) above `main()` when the definition sits below `main()`.
4. **Value Parameters vs. Reference Parameters (`int` vs. `int&`):**
   - **Pass-by-value (`void addTenCopy(int minutes)`):** Receives an independent copy of the argument; modifying `minutes` inside the function does **not** alter `studied` in `main()`.
   - **Pass-by-reference (`void addTenActual(int& minutes)` / `void addTen(int& minutes)`):** Receives a reference alias to the caller's variable; `minutes += 10;` modifies the original variable in `main()` directly.
5. **Struct Definition Scope (Outside vs. Inside `main()`):**
   - **Outside `main()` (`07_struct_outside_main.cpp`, `09_complete_tracker.cpp`):** Gives `struct StudySession` file-wide scope so helper functions such as `void showSession(StudySession session);` can accept or return it.
   - **Inside `main()` (`08_struct_inside_main.cpp`):** Restricts `StudySession` to `main()`'s local block scope; external functions cannot reference that type.

---

## 4. Algorithm (Stage 09: Complete Study Session Tracker)

1. **Include headers:** Include `<iostream>` and `<string>`.
2. **Define `StudySession` at file scope:** Group `std::string subject;` and `int minutes{0};` so all functions can use the struct.
3. **Define `addTen(int& minutes)`:** Add `10` to `minutes` by reference so changes persist in the caller.
4. **Declare `showSession(StudySession session)` prototype** above `main()` and define it below `main()` to print `<subject>: <minutes> minutes\n`.
5. **Inside `main()`:**
   1. Initialize `StudySession today{"C++", 0};`.
   2. Prompt `"Minutes studied? "` and read `std::cin >> today.minutes;`.
   3. Call `showSession(today);` to display the initial minutes.
   4. Call `addTen(today.minutes);` to add 10 minutes in place.
   5. Call `showSession(today);` again to display the updated minutes.
6. **Return `0` and stop.**

---

## 5. Complete C++ Programs (`completed/`)

### Stage 01 — [`completed/01_first_output.cpp`](completed/01_first_output.cpp)

```cpp
#include <iostream>

int main() {
    std::cout << "Study Session Tracker\n";
    return 0;
}
```

### Stage 02 — [`completed/02_minutes_input.cpp`](completed/02_minutes_input.cpp)

```cpp
#include <iostream>

int main() {
    int minutes{0};
    std::cout << "Minutes studied? ";
    std::cin >> minutes;
    std::cout << "You studied " << minutes << " minutes.\n";
    return 0;
}
```

### Stage 03 — [`completed/03_two_scopes.cpp`](completed/03_two_scopes.cpp)

```cpp
#include <iostream>

namespace Morning { int minutes{25}; }
namespace Evening { int minutes{40}; }

int main() {
    std::cout << "Morning: " << Morning::minutes << "\n";
    std::cout << "Evening: " << Evening::minutes << "\n";
    return 0;
}
```

### Stage 04 — [`completed/04_function_above_main.cpp`](completed/04_function_above_main.cpp)

```cpp
#include <iostream>

int doubled(int minutes) {
    return minutes * 2;
}

int main() {
    int minutes{0};
    std::cout << "Minutes studied? ";
    std::cin >> minutes;
    std::cout << "Doubled: " << doubled(minutes) << "\n";
    return 0;
}
```

### Stage 05 — [`completed/05_function_below_main.cpp`](completed/05_function_below_main.cpp)

```cpp
#include <iostream>

int doubled(int minutes);

int main() {
    int minutes{0};
    std::cout << "Minutes studied? ";
    std::cin >> minutes;
    std::cout << "Doubled: " << doubled(minutes) << "\n";
    return 0;
}

int doubled(int minutes) {
    return minutes * 2;
}
```

### Stage 06 — [`completed/06_value_and_reference.cpp`](completed/06_value_and_reference.cpp)

```cpp
#include <iostream>

void addTenCopy(int minutes) {
    minutes += 10;
}

void addTenActual(int& minutes) {
    minutes += 10;
}

int main() {
    int studied{25};
    std::cout << "Start: " << studied << "\n";
    addTenCopy(studied);
    std::cout << "After copy: " << studied << "\n";
    addTenActual(studied);
    std::cout << "After reference: " << studied << "\n";
    return 0;
}
```

### Stage 07 — [`completed/07_struct_outside_main.cpp`](completed/07_struct_outside_main.cpp)

```cpp
#include <iostream>
#include <string>

struct StudySession {
    std::string subject;
    int minutes{0};
};

int main() {
    StudySession today{"C++", 25};
    std::cout << today.subject << ": " << today.minutes << " minutes\n";
    return 0;
}
```

### Stage 08 — [`completed/08_struct_inside_main.cpp`](completed/08_struct_inside_main.cpp)

```cpp
#include <iostream>
#include <string>

int main() {
    struct StudySession {
        std::string subject;
        int minutes{0};
    };

    StudySession today{"C++", 25};
    std::cout << today.subject << ": " << today.minutes << " minutes\n";
    return 0;
}
```

### Stage 09 — [`completed/09_complete_tracker.cpp`](completed/09_complete_tracker.cpp)

```cpp
#include <iostream>
#include <string>

struct StudySession {
    std::string subject;
    int minutes{0};
};

void addTen(int& minutes) {
    minutes += 10;
}

void showSession(StudySession session);

int main() {
    StudySession today{"C++", 0};
    std::cout << "Minutes studied? ";
    std::cin >> today.minutes;
    showSession(today);
    addTen(today.minutes);
    showSession(today);
    return 0;
}

void showSession(StudySession session) {
    std::cout << session.subject << ": " << session.minutes << " minutes\n";
}
```

---

## 6. Test Data and Observed Output

All nine `.cpp` programs were compiled with `g++ -std=c++17 -Wall -Wextra -pedantic <file>.cpp -o <exe>` (exit code `0`).

| Stage | File | Test / Input | Verbatim Observed Output |
|---|---|---|---|
| 01 | `01_first_output.cpp` | Original title / Changed title | `Study Session Tracker` / `My C++ Session` |
| 02 | `02_minutes_input.cpp` | `25` / `40` | `Minutes studied? You studied 25 minutes.` / `Minutes studied? You studied 40 minutes.` |
| 03 | `03_two_scopes.cpp` | Original order / Reversed order | `Morning: 25` + `Evening: 40` / `Evening: 40` + `Morning: 25` |
| 04 | `04_function_above_main.cpp` | `25` / `40` | `Minutes studied? Doubled: 50` / `Minutes studied? Doubled: 80` |
| 05 | `05_function_below_main.cpp` | `25` / `40` | `Minutes studied? Doubled: 50` / `Minutes studied? Doubled: 80` |
| 06 | `06_value_and_reference.cpp` | Start `25` / Start `40` | `Start: 25`, `After copy: 25`, `After reference: 35` / `Start: 40`, `After copy: 40`, `After reference: 50` |
| 07 | `07_struct_outside_main.cpp` | `{"C++", 25}` / `{"Algorithms", 45}` | `C++: 25 minutes` / `Algorithms: 45 minutes` |
| 08 | `08_struct_inside_main.cpp` | `{"C++", 25}` / `{"Data Structures", 50}` | `C++: 25 minutes` / `Data Structures: 50 minutes` |
| 09 | `09_complete_tracker.cpp` | `25` / `40` | `Minutes studied? C++: 25 minutes` + `C++: 35 minutes` / `Minutes studied? C++: 40 minutes` + `C++: 50 minutes` |

### Stage 05 Missing-Prototype Diagnostic Tested

When `int doubled(int minutes);` was temporarily omitted above `main()` in `05_function_below_main.cpp`, `g++` exited with code `1` and emitted:

```text
05_function_below_main.cpp: In function 'int main()':
05_function_below_main.cpp:7:33: error: 'doubled' was not declared in this scope; did you mean 'double'?
    7 |     std::cout << "Doubled: " << doubled(minutes) << "\n";
      |                                 ^~~~~~~
      |                                 double
```

Restoring the forward prototype `int doubled(int minutes);` above `main()` resolved the error (exit code `0`).

---

## 7. Result

All nine C++17 Study Session Tracker programs (`01_first_output.cpp` through `09_complete_tracker.cpp`) compiled and executed cleanly under `g++ 16.2.0` (`-std=c++17 -Wall -Wextra -pedantic`), matching every pre-run prediction across all required inputs and variations, and verifying pass-by-value vs. pass-by-reference semantics, forward declarations, namespaces, and `struct` scope.

---

## 8. Evidence & LMS Submission Bundle

- **Stage 09 Screenshot:** [`evidence/Aaryan_Punjani_09_complete_tracker_output.png`](evidence/Aaryan_Punjani_09_complete_tracker_output.png) — Shows clean C++17 compilation (`0 warnings, 0 errors`) and both verification runs (`25 -> 25 / 35`, `40 -> 40 / 50`).
- **Completed Workbook:** [`Study_Session_Tracker_Cpp_Student_Workbook.docx`](Study_Session_Tracker_Cpp_Student_Workbook.docx)
- **LMS Submission Folder (`submission/`):**
  - [`submission/Aaryan_Punjani_Study_Session_Tracker_Cpp_Student_Workbook.docx`](submission/Aaryan_Punjani_Study_Session_Tracker_Cpp_Student_Workbook.docx)
  - [`submission/Aaryan_Punjani_Study_Session_Tracker_Cpp_Files.zip`](submission/Aaryan_Punjani_Study_Session_Tracker_Cpp_Files.zip) (contains only the 9 `.cpp` files from `completed/`)
  - [`submission/Aaryan_Punjani_09_complete_tracker_output.png`](submission/Aaryan_Punjani_09_complete_tracker_output.png)

*(Note: Insert Registration Number into the three `submission/` filenames if required by the LMS upload naming rule.)*

---

## 9. Instructor Signature

| Field | Entry |
|---|---|
| **Student Name** | Aaryan Punjani |
| **Date Submitted** | 2026-12-05 |
| **Verification Status** | Completed and Verified (Stages 01–09, Submission Bundle, Screenshot) |
| **Instructor / Faculty Name** | ______________________________ |
| **Instructor Signature** | ______________________________ |
| **Date of Sign-off** | ______________________________ |
