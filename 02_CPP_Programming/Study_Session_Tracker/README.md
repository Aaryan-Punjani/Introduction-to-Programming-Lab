# Study Session Tracker in C++

This guided project follows slides 1-32 of **C++ Program Basics to Classes**. Complete the nine short programs in order. Each adds one concept to the same study-session example. The project ends with a struct and functions; classes are in the next lesson.

The student workbook contains a complete worked program for each stage, a plain-language explanation, a related task, predictions, tests, and a submission checklist. Follow **Read → Run the example → Predict → Build your task → Run → Observe → Explain → Extend**. Run the corresponding program in `examples/` first. Then start from the file in `starter/` and save your completed copy in your own work folder. Do not open the instructor solutions while completing the activity.

## Recommended: online C++ compiler

1. Open the [Programiz Online C++ Compiler](https://www.programiz.com/cpp-programming/online-compiler/).
2. Select and clear the sample code in the editor.
3. Copy **one** program from `examples/` into the editor and run it. Read its explanation in the workbook. Then replace it with the corresponding program from `starter/` and complete its TODOs.
4. Enter the test input in the site's input area when the program needs input, then select **Run**. If the interface instead prompts for input during execution, enter it there.
5. Compare the output with the workbook. Copy each completed program into a local `.cpp` file before replacing it with the next stage. A browser session is not your permanent submission copy.

An equivalent modern online C++ compiler is acceptable if it supports standard C++ input and output. Run one program at a time: every example and starter has its own `main()`.

## Optional: VS Code

Install a C++ compiler and the Microsoft C/C++ extension, open your personal project folder, and open the stage file. On macOS, use the play button and choose **C/C++: clang++ build and debug active file**; choose `clang++`, not `clang`, for C++. For a reliable terminal route, run `clang++ -std=c++17 02_minutes_input.cpp -o 02_minutes_input` and then `./02_minutes_input`. On Windows with GCC, use `g++ -std=c++17 02_minutes_input.cpp -o 02_minutes_input.exe` and then `./02_minutes_input.exe`. Use the integrated terminal for programs that require input.

## Optional: legacy Turbo C++ interface

In a classic Turbo C++ IDE, use **File → New**, save a `.CPP` file, use **Compile → Compile** (commonly Alt+F9), then **Run → Run** (commonly Ctrl+F9), and **Window → User Screen** (commonly Alt+F5) to view output. Key assignments can vary by version. The common DOS-era Turbo C++ does **not** support this project's standard `<iostream>`, `std::`, `std::string`, and brace initialization as written. Use the online compiler or a current VS Code compiler for the project; do not change the course examples to legacy syntax.

## Submit

- The nine completed `.cpp` files, each named as in `starter/`.
- The completed student workbook with predictions and observations.
- One screenshot of the final program's input and output.
- A short explanation of the difference between a value parameter and a reference parameter, and of a struct defined inside versus outside `main()`.

Sources for tool procedures: [Programiz C++ compiler](https://www.programiz.com/cpp-programming/online-compiler/), [Microsoft VS Code C++ on macOS](https://code.visualstudio.com/docs/cpp/config-clang-mac), [Borland Turbo C++ 3.0 User's Guide](https://www.bitsavers.org/pdf/borland/turbo_c/Turbo_C%2B%2B_3.0_Users_Guide_1992.pdf).
