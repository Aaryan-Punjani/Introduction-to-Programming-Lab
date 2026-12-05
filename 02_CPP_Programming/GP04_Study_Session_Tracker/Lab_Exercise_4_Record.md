# Lab Exercise 4 (GP04): Study Session Tracker — Classes, Encapsulation, Independent Objects, and Dynamic Memory

**Date:** 05 December 2026  
**Experiment Title:** Lab Exercise 4 (GP04): Study Session Tracker  
**Student Name:** Aaryan Punjani  
**Workbook:** [`workbook/23SU01MIS1_GP04_Student_Guided_Project_Book.docx`](workbook/23SU01MIS1_GP04_Student_Guided_Project_Book.docx)  
**Source Directory:** [`src/`](src/) (`01_study_record.cpp` – `05_pointers_and_memory.cpp`, `challenge_1.cpp`, `challenge_2.cpp`)  
**Compiler:** `g++.EXE (MinGW-W64 x86_64-ucrt-posix-seh, built by Brecht Sanders, r3) 16.2.0` (`-std=c++17 -Wall -Wextra`)

---

## 1. Date and Experiment Title

- **Date:** 05 December 2026
- **Experiment Title:** Lab Exercise 4 (GP04): Study Session Tracker — Structs, Functions & Scope, Validated Classes, Independent Objects, and Pointers & Dynamic Memory

---

## 2. Aim

To develop and verify five progressive C++17 stages (`01_study_record.cpp` through `05_pointers_and_memory.cpp`) and two guided challenges (`challenge_1.cpp`, `challenge_2.cpp`) that evolve the Study Session Tracker from a basic `struct` record to encapsulated `class` objects with validated state, independent object instances, and explicit dynamic memory management (`new`, `delete`, `nullptr`).

---

## 3. Concepts Used

1. **Structures (`struct StudySession`):** Grouping `std::string subject` and `int minutes` into one composite record terminated by `;`.
2. **Pass-by-Value vs. Pass-by-Reference (`StudySession` vs. `StudySession&`):** Passing by value copies the object (`changeCopy`), whereas passing by reference (`addFive`) mutates the caller's object directly; type scope vs. local object scope.
3. **Classes & Encapsulation (`class StudySession`):** Private-by-default data (`int minutes{0};`), public validating mutator (`bool setMinutes(int value)` enforcing `0 <= value <= 180`), and read-only accessor (`int getMinutes() const`).
4. **Constructors & Independent Objects:** Initializing objects at creation via `StudySession(int initial)` and maintaining independent per-object state (`morning` vs. `evening`).
5. **Pointers & Dynamic Memory (`StudySession*`, `&`, `->`, `(*p).`, `new`, `delete`, `nullptr`):** Observing an automatic object via `&local` (never deleted), allocating a heap object with `new`, releasing it exactly once with `delete`, and assigning `nullptr` to prevent dangling-pointer reuse.
6. **Stream Input Validation (`!(std::cin >> entered)`):** Rejecting non-integer tokens (`abc`) and out-of-range integers (`< 0` or `> 180`) cleanly before updating state or allocating dynamic memory.

---

## 4. Algorithm

### 4.1 Guided Stages 1–5 Summary

1. **Stage 1 (`01_study_record.cpp`):** Define `struct StudySession { std::string subject; int minutes; };`, instantiate `today` and `evening` in `main()`, and print each member using `.`.
2. **Stage 2 (`02_functions_and_scope.cpp`):** Define `StudySession` at file scope, call `changeCopy(today)` (by value) and `addFive(today)` (by reference via prototype above `main()`), and observe that only the reference modifies `today.minutes`.
3. **Stage 3 (`03_validated_class.cpp`):** Encapsulate `minutes{0}` privately inside `class StudySession`, read `entered` from `std::cin` (exiting `1` on non-integer input), validate `0..180` in `setMinutes()`, and display `getMinutes()`.
4. **Stage 4 (`04_independent_objects.cpp`):** Construct `morning{25}` and `evening{40}`, update `morning.setMinutes(30)`, `evening.setMinutes(50)`, test rejected `morning.setMinutes(-5)`, and print `Morning`, `Evening`, and `Total`.
5. **Stage 5 (`05_pointers_and_memory.cpp`):** Point `view = &local` at an automatic object, dynamically allocate `extra = new StudySession{55}`, access via `->` and `(*extra).`, then `delete extra;` and set `extra = nullptr;`.

### 4.2 Challenge 1 (`challenge_1.cpp`) — Independent Morning & Evening Records

1. Define `class StudySession` with private `int minutes{0}`, default constructor `StudySession() = default;`, `explicit StudySession(int initial)`, validating `bool setMinutes(int value)` (`0..180`), and `int getMinutes() const`.
2. In `main()`, declare two independent objects `StudySession morning;` and `StudySession evening;` plus `int entered{0};`.
3. Prompt for morning minutes; if `!(std::cin >> entered) || !morning.setMinutes(entered)`, print `Invalid morning duration. Enter an integer from 0 to 180.` and return `1`.
4. Prompt for evening minutes; if `!(std::cin >> entered) || !evening.setMinutes(entered)`, print `Invalid evening duration. Enter an integer from 0 to 180.` and return `1`.
5. Print `Morning`, `Evening`, and `morning.getMinutes() + evening.getMinutes()`, then return `0`.

### 4.3 Challenge 2 (`challenge_2.cpp`) — Validated Dynamic Allocation & Release

1. Define `class StudySession` with private `int minutes{0}`, `explicit StudySession(int value) : minutes(value) {}`, and `int getMinutes() const`.
2. Prompt for `entered`; if `!(std::cin >> entered) || entered < 0 || entered > 180`, print `Invalid duration. Enter an integer from 0 to 180.` and return `1` before allocating.
3. Allocate `StudySession* session = new StudySession{entered};`.
4. Print `Dynamic session minutes: <session->getMinutes()>`.
5. Release with `delete session;`, set `session = nullptr;`, print `Object released safely.`, and return `0`.

---

## 5. Complete C++ Programs (`src/`)

### 5.1 [`src/01_study_record.cpp`](src/01_study_record.cpp)

```cpp
#include <iostream>  // Provides cin and cout.
#include <string>    // Provides the string text type.

struct StudySession {
    std::string subject;
    int minutes;
};  // A type definition ends with a semicolon.

int main() {
    StudySession today{"Mathematics", 40};
    StudySession evening{"Physics", 15};
    std::cout << "Subject: " << today.subject << '\n';
    std::cout << "Minutes: " << today.minutes << '\n';
    std::cout << "Evening subject: " << evening.subject << '\n';
    std::cout << "Evening minutes: " << evening.minutes << '\n';
    return 0;
}
```

### 5.2 [`src/02_functions_and_scope.cpp`](src/02_functions_and_scope.cpp)

```cpp
#include <iostream>
#include <string>

struct StudySession {  // Type visible to both functions.
    std::string subject;
    int minutes;
};

void changeCopy(StudySession session) {
    session.minutes += 10;  // Changes only the copy.
}

void addFive(StudySession& session);  // Prototype.

int main() {
    StudySession today{"C++", 40};  // Local object.
    changeCopy(today);
    std::cout << "After copy: " << today.minutes << '\n';
    addFive(today);
    std::cout << "After reference: " << today.minutes << '\n';
    return 0;
}

void addFive(StudySession& session) {
    session.minutes += 10;  // Changes the caller's object.
}
```

### 5.3 [`src/03_validated_class.cpp`](src/03_validated_class.cpp)

```cpp
#include <iostream>

class StudySession {
    int minutes{0};  // Private by default in a class.

public:
    bool setMinutes(int value) {
        if (value < 0 || value > 180) {
            return false;  // Leave the old value unchanged.
        }
        minutes = value;
        return true;
    }

    int getMinutes() const {
        return minutes;  // Read without changing the object.
    }
};

int main() {
    StudySession today;
    int entered;
    std::cout << "Enter minutes (0 to 180): ";
    if (!(std::cin >> entered)) {  // Reject non-integer input.
        std::cout << "Input must be an integer.\n";
        return 1;
    }
    if (!today.setMinutes(entered)) {
        std::cout << "Duration rejected.\n";
    }
    std::cout << "Stored minutes: " << today.getMinutes() << '\n';
    return 0;
}
```

### 5.4 [`src/04_independent_objects.cpp`](src/04_independent_objects.cpp)

```cpp
#include <iostream>

class StudySession {
    int minutes{0};

public:
    StudySession(int initial) {  // Constructor: no return type.
        setMinutes(initial);
    }

    void setMinutes(int value) {
        if (value >= 0 && value <= 180) {
            minutes = value;
        }
    }

    int getMinutes() const { return minutes; }
};

int main() {
    StudySession morning{25};
    StudySession evening{40};
    morning.setMinutes(30);
    evening.setMinutes(50);
    morning.setMinutes(-5);
    std::cout << "Morning: " << morning.getMinutes() << '\n';
    std::cout << "Evening: " << evening.getMinutes() << '\n';
    std::cout << "Total: "
              << morning.getMinutes() + evening.getMinutes()
              << '\n';
    return 0;
}
```

### 5.5 [`src/05_pointers_and_memory.cpp`](src/05_pointers_and_memory.cpp)

```cpp
#include <iostream>

class StudySession {
    int minutes;

public:
    StudySession(int value) : minutes(value) {}

    int getMinutes() const { return minutes; }
};

int main() {
    StudySession local{35};
    StudySession* view = &local;  // Address of existing object.
    std::cout << "Local: " << view->getMinutes() << '\n';

    StudySession* extra = new StudySession{55};
    std::cout << "Dynamic: " << extra->getMinutes() << '\n';
    std::cout << "Same access: " << (*extra).getMinutes() << '\n';

    delete extra;     // Release exactly this new allocation.
    extra = nullptr;  // Do not access the released object.
    return 0;
}
```

### 5.6 [`src/challenge_1.cpp`](src/challenge_1.cpp)

```cpp
#include <iostream>

class StudySession {
    int minutes{0};

public:
    StudySession() = default;

    explicit StudySession(int initial) {
        setMinutes(initial);
    }

    bool setMinutes(int value) {
        if (value < 0 || value > 180) {
            return false;
        }
        minutes = value;
        return true;
    }

    int getMinutes() const { return minutes; }
};

int main() {
    StudySession morning;
    StudySession evening;
    int entered{0};

    std::cout << "Morning minutes (0 to 180): ";
    if (!(std::cin >> entered) || !morning.setMinutes(entered)) {
        std::cout << "Invalid morning duration. Enter an integer from 0 to 180.\n";
        return 1;
    }

    std::cout << "Evening minutes (0 to 180): ";
    if (!(std::cin >> entered) || !evening.setMinutes(entered)) {
        std::cout << "Invalid evening duration. Enter an integer from 0 to 180.\n";
        return 1;
    }

    std::cout << "Morning: " << morning.getMinutes() << '\n';
    std::cout << "Evening: " << evening.getMinutes() << '\n';
    std::cout << "Total: "
              << morning.getMinutes() + evening.getMinutes()
              << '\n';
    return 0;
}
```

### 5.7 [`src/challenge_2.cpp`](src/challenge_2.cpp)

```cpp
#include <iostream>

class StudySession {
    int minutes{0};

public:
    explicit StudySession(int value) : minutes(value) {}

    int getMinutes() const { return minutes; }
};

int main() {
    int entered{0};
    std::cout << "Enter minutes (0 to 180): ";
    if (!(std::cin >> entered) || entered < 0 || entered > 180) {
        std::cout << "Invalid duration. Enter an integer from 0 to 180.\n";
        return 1;
    }

    StudySession* session = new StudySession{entered};
    std::cout << "Dynamic session minutes: " << session->getMinutes() << '\n';

    delete session;
    session = nullptr;
    std::cout << "Object released safely.\n";
    return 0;
}
```

---

## 6. Test Data and Observed Output

All programs were compiled cleanly with `g++ -std=c++17 -Wall -Wextra <file>.cpp -o lab.exe` (`0` warnings, `0` errors).

### 6.1 Stages 1–5 Observed Outputs

| Stage | Configuration / Input | Exit Code | Verbatim Observed Output |
|---|---|---|---|
| Stage 1 (Base) | `today{"C++", 25}` | `0` | `Subject: C++` / `Minutes: 25` |
| Stage 1 (Final) | `today{"Mathematics", 40}`, `evening{"Physics", 15}` | `0` | `Subject: Mathematics` / `Minutes: 40` / `Evening subject: Physics` / `Evening minutes: 15` |
| Stage 2 (Base) | Start `25`, increment `5` | `0` | `After copy: 25` / `After reference: 30` |
| Stage 2 (Change 1) | Start `40`, increment `5` | `0` | `After copy: 40` / `After reference: 45` |
| Stage 2 (Final) | Start `40`, increment `10` | `0` | `After copy: 40` / `After reference: 50` |
| Stage 3 | `35` / `0` / `180` | `0` | `Stored minutes: 35` / `Stored minutes: 0` / `Stored minutes: 180` |
| Stage 3 | `181` / `-4` | `0` | `Duration rejected.` / `Stored minutes: 0` |
| Stage 3 | `abc` | `1` | `Input must be an integer.` |
| Stage 4 (Base) | `morning{25}->30`, `evening{40}` | `0` | `Morning: 30` / `Evening: 40` / `Total: 70` |
| Stage 4 (Final) | `evening->50`, `morning.setMinutes(-5)` rejected | `0` | `Morning: 30` / `Evening: 50` / `Total: 80` |
| Stage 5 (Base) | `local{25}`, `extra = new StudySession{40}` | `0` | `Local: 25` / `Dynamic: 40` / `Same access: 40` |
| Stage 5 (Final) | `local{35}`, `extra = new StudySession{55}` | `0` | `Local: 35` / `Dynamic: 55` / `Same access: 55` |

### 6.2 Stage 3 Private-Access Compiler Diagnostic

When `today.minutes = -4;` was temporarily inserted inside `main()` in `src/03_validated_class.cpp`, GCC rejected compilation with exit code `1`:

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

Removing `today.minutes = -4;` and using `today.setMinutes(entered)` restored clean compilation (`exit code 0`).

---

## 7. Result

All five guided stages (`01_study_record.cpp` through `05_pointers_and_memory.cpp`) and both challenge programs (`challenge_1.cpp`, `challenge_2.cpp`) compiled with zero warnings under `g++ -std=c++17 -Wall -Wextra` and passed every valid, boundary (`0`, `180`), and invalid-input (`-1`, `-4`, `-5`, `181`, `abc`) test case, demonstrating `struct` grouping, pass-by-value vs. pass-by-reference, `class` encapsulation, independent object state, and safe dynamic memory lifecycle (`new`/`delete`/`nullptr`).

---

## 8. Challenge 1 & 2 Evidence and Supporting Screenshots

### 8.1 Challenge 1 (`src/challenge_1.cpp`) Observed Outputs

- **Inputs `25` and `40` (Exit `0`):**
  ```text
  Morning minutes (0 to 180): Evening minutes (0 to 180): Morning: 25
  Evening: 40
  Total: 65
  ```
- **Inputs `0` and `180` (Exit `0`):**
  ```text
  Morning minutes (0 to 180): Evening minutes (0 to 180): Morning: 0
  Evening: 180
  Total: 180
  ```
- **Inputs `25` and `181` (Exit `1`):**
  ```text
  Morning minutes (0 to 180): Evening minutes (0 to 180): Invalid evening duration. Enter an integer from 0 to 180.
  ```
- **Input `abc` (Exit `1`):**
  ```text
  Morning minutes (0 to 180): Invalid morning duration. Enter an integer from 0 to 180.
  ```
- **Inputs `-5` and `30` (Exit `1`):**
  ```text
  Morning minutes (0 to 180): Invalid morning duration. Enter an integer from 0 to 180.
  ```

### 8.2 Challenge 2 (`src/challenge_2.cpp`) Observed Outputs

- **Input `45` (Exit `0`):**
  ```text
  Enter minutes (0 to 180): Dynamic session minutes: 45
  Object released safely.
  ```
- **Input `-1` (Exit `1`):**
  ```text
  Enter minutes (0 to 180): Invalid duration. Enter an integer from 0 to 180.
  ```
- **Input `abc` (Exit `1`):**
  ```text
  Enter minutes (0 to 180): Invalid duration. Enter an integer from 0 to 180.
  ```
- **Input `0` (Exit `0`):**
  ```text
  Enter minutes (0 to 180): Dynamic session minutes: 0
  Object released safely.
  ```
- **Input `180` (Exit `0`):**
  ```text
  Enter minutes (0 to 180): Dynamic session minutes: 180
  Object released safely.
  ```

*(After `delete session;`, the dynamically allocated object's lifetime ends and accessing its memory would cause undefined dangling-pointer behaviour; assigning `session = nullptr;` prevents accidental reuse.)*

### 8.3 Evidence Screenshots

- [`evidence/01_output.png`](evidence/01_output.png) — Stage 1 base and modified outputs
- [`evidence/02_output.png`](evidence/02_output.png) — Stage 2 base, start 40/+5, and start 40/+10 outputs
- [`evidence/03_output.png`](evidence/03_output.png) — Stage 3 valid/invalid tests and private-access compiler diagnostic
- [`evidence/04_output.png`](evidence/04_output.png) — Stage 4 independent objects and rejected `-5` update
- [`evidence/05_output.png`](evidence/05_output.png) — Stage 5 local pointer vs. `new`/`delete` dynamic object
- [`evidence/challenge_1.png`](evidence/challenge_1.png) — Challenge 1 all 5 test cases
- [`evidence/challenge_2.png`](evidence/challenge_2.png) — Challenge 2 all 5 test cases

---

## 9. Faculty Remarks & Instructor Signature

**Faculty Remarks:**

______________________________________________________________________________

______________________________________________________________________________

______________________________________________________________________________

| Field | Entry |
|---|---|
| **Student Name** | Aaryan Punjani |
| **Student Signature** | ______________________________ |
| **Date Completed** | 2026-12-05 |
| **Faculty / Mentor Name** | Dr. C. Rajesh Babu |
| **Faculty Signature** | ______________________________ |
| **Date of Sign-off** | ______________________________ |
