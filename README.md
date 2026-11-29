# C and C++ quickstart
*Essential notes by Renato Lins*

![Repository Banner](./banner/banner.png)

C was created by Dennis Ritchie at Bell Labs in the early 1970s, with one very practical goal: rewriting the Unix operating system in a language that was portable, yet still fast and close to the hardware. A few years later, in 1979, Bjarne Stroustrup (also at Bell Labs) started working on "C with Classes", an extension of C that added the ability to organize programs around objects. In 1983 it was renamed __C++__ (the `++` is C's increment operator, so the name means "one step beyond C"). Half a century later, these two languages are still the foundation under operating systems, browsers, databases, embedded devices and, of course, game engines like __Unreal Engine__.

__C and C++ are two different languages:__ C++ started as a superset of C, and almost every C program is also a valid C++ program. But modern C++ has grown into a very different language, with classes, templates, a huge standard library and automatic resource management. A good way to think about it is that C teaches you how the machine works, and C++ gives you the tools to build big programs on top of that knowledge without losing performance.

__Standards and versions:__ Both languages are standardized by ISO committees, and their versions are named after the year they were published. When you read "C99", "C17", "C++11" or "C++20" in this tutorial, they refer to versions of those standards. C++11 was such a big update that people started calling everything after it __"Modern C++"__, and since then a new C++ version is released every three years.

```mermaid
timeline
    title Key moments in C and C++ history
    1972 : Dennis Ritchie creates C at Bell Labs to rewrite Unix
    1978 : The C Programming Language book (by Kernighan and Ritchie) is published
    1979 : Bjarne Stroustrup starts C with Classes
    1985 : C++ is released commercially
    1989 : ANSI C (C89) - the first C standard
    1998 : C++98 - the first ISO C++ standard, with the STL
    1999 : C99 - line comments, stdbool.h, stdint.h
    2011 : C++11 - auto, lambdas, smart pointers, move semantics
         : C11 - threads and atomics
    2014 : Unreal Engine 4 is released with full C++ source code access
    2017 : C++17 - optional, variant, structured bindings, filesystem
    2020 : C++20 - concepts, ranges, coroutines, modules
    2022 : Unreal Engine 5 is released
    2024 : C++23 - print, expected, ranges improvements
         : C23 - bool, true, false and nullptr become keywords
```

__Why this tutorial teaches C first:__ Unreal Engine uses C++, so why bother with C? Because C++ was built on top of C, and the hardest ideas in C++ (memory, pointers, how code becomes an executable) are much easier to understand without classes and templates in the way. Once you know what the machine is doing, every C++ feature will make sense as "a safer and more convenient way" of doing something you already understand. The tutorial is organized as a progression, where each chapter builds on the previous ones:

```mermaid
---
config:
  flowchart:
    wrappingWidth: 1000
---
flowchart LR
    A["Setup and<br/>Hello World<br/>(Chapters 1-2)"] --> B["C fundamentals<br/>variables, loops,<br/>functions<br/>(Chapters 3-6)"]
    B --> C["C and the machine<br/>pointers, memory,<br/>structs, linking<br/>(Chapters 7-11)"]
    C --> D["C++ and objects<br/>classes, inheritance,<br/>templates<br/>(Chapters 12-16)"]
    D --> E["Modern C++<br/>STL, smart pointers,<br/>lambdas, C++20/23<br/>(Chapters 17-22)"]
    E --> F["Final chapter<br/>a small game<br/>(Chapter 23)"]
    F --> G["BONUS<br/>From here to<br/>Unreal Engine"]
```

__How to use this tutorial:__ Almost every example is a complete program that you can copy, compile and run, so type them, break them, and see what happens. The best way to learn these languages is by reading compiler errors and fixing them yourself. Chapters that cover topics with a direct equivalent in Unreal Engine end with an __Unreal Engine connection__ note, so by the time you open Unreal for the first time, its code will look familiar. At the end you'll find a final chapter where we build a small game using most of what was learned, some proposed exercises (with answers), and a BONUS section about taking your first steps in Unreal Engine.

__Before you start, install Visual Studio Community:__ If you're on Windows, the best first step is to install __Visual Studio Community__ (__visualstudio.microsoft.com__), the free edition of Microsoft's IDE (Visual Studio, not Visual Studio Code). Select the __"Desktop development with C++"__ workload during the installation, and that one installer gives you everything you need to start writing C and C++: the MSVC compiler, an editor, a debugger and support for CMake projects. Unreal Engine also requires it on Windows, so the time isn't wasted. Chapter 2 walks through the installation, and also covers the options for macOS and Linux.

## Table of Contents

- [1. Considerations: What are C and C++, and why learn them](#1-considerations-what-are-c-and-c-and-why-learn-them)
- [2. Setting up your machine: compilers, editors and your first Hello World](#2-setting-up-your-machine-compilers-editors-and-your-first-hello-world)
- [3. Programming fundamentals (C)](#3-programming-fundamentals-c)
- [4. Variables, data types and operators (C)](#4-variables-data-types-and-operators-c)
- [5. Conditionals and loops (C)](#5-conditionals-and-loops-c)
- [6. Functions, scope and recursion (C)](#6-functions-scope-and-recursion-c)
- [7. Arrays, strings and pointers (C)](#7-arrays-strings-and-pointers-c)
- [8. Memory management: stack, heap, malloc and free (C)](#8-memory-management-stack-heap-malloc-and-free-c)
- [9. Structs, enums and unions (C)](#9-structs-enums-and-unions-c)
- [10. Compilation, linking and header files (C)](#10-compilation-linking-and-header-files-c)
- [11. Procedural programming and function pointers (C)](#11-procedural-programming-and-function-pointers-c)
- [12. From C to C++: references, namespaces and function overloading (C++)](#12-from-c-to-c-references-namespaces-and-function-overloading-c)
- [13. Object-oriented programming: classes and objects (C++)](#13-object-oriented-programming-classes-and-objects-c)
- [14. Constructors, destructors and encapsulation (C++)](#14-constructors-destructors-and-encapsulation-c)
- [15. Inheritance and polymorphism (C++)](#15-inheritance-and-polymorphism-c)
- [16. Operator overloading and templates (C++)](#16-operator-overloading-and-templates-c)
- [17. Standard Template Library (STL) (C++)](#17-standard-template-library-stl-c)
- [18. Memory management: RAII and smart pointers (C++)](#18-memory-management-raii-and-smart-pointers-c)
- [19. Copy semantics and move semantics (C++)](#19-copy-semantics-and-move-semantics-c)
- [20. Lambdas, iterators and algorithms (C++)](#20-lambdas-iterators-and-algorithms-c)
- [21. Exception handling and error management (C++)](#21-exception-handling-and-error-management-c)
- [22. Modern C++: C++17, C++20 and C++23 (C++)](#22-modern-c-c17-c20-and-c23-c)
- [23. Final chapter: Building a small game (Gem Crawler)](#23-final-chapter-building-a-small-game-gem-crawler)
- [Proposed exercises and answers](#proposed-exercises-and-answers)
- [BONUS - From here to Unreal Engine](#bonus---from-here-to-unreal-engine)

---

### 1. Considerations: What are C and C++, and why learn them

__Compiled languages, close to the hardware:__ Languages like JavaScript and Python are usually run by another program (an interpreter or a virtual machine) that reads your code while it runs. C and C++ are __compiled__ ahead of time: a program called a __compiler__ translates your source code into machine code, the native instructions of your processor, and produces an executable file (like a `.exe` on Windows). When you run it, there is nothing between your program and the CPU. This is a big part of why they are so fast.

```mermaid
---
config:
  flowchart:
    wrappingWidth: 1000
---
flowchart LR
    subgraph Compiled["Compiled (C and C++)"]
        direction LR
        S1["main.cpp<br/>(source code)"] --> C1["Compiler +<br/>Linker"] --> E1["game.exe<br/>(machine code)"] --> CPU1["CPU runs it<br/>directly"]
    end
    subgraph Interpreted["Interpreted (JavaScript, Python)"]
        direction LR
        S2["script.js<br/>(source code)"] --> I2["Interpreter / VM<br/>reads it while running"] --> CPU2["CPU"]
    end
```

__Performance and control:__ C and C++ give you direct control over memory and over how your data is laid out, with no garbage collector pausing your program at random moments. C++ follows the __zero-overhead principle__, summarized by Bjarne Stroustrup as "what you don't use, you don't pay for, and what you do use, you couldn't hand-code any better".

__They are everywhere:__ Even if you've never written a line of C or C++, you use software written in them every day:

| Area | Examples written (mostly) in C or C++ |
|---|---|
| Operating systems | Linux kernel, Windows, the core of macOS and iOS |
| Browsers and runtimes | Chrome, Firefox, the V8 JavaScript engine, Node.js, the CPython interpreter |
| Databases | MySQL, PostgreSQL, SQLite, Redis |
| Game engines | Unreal Engine, the core of Unity, Godot, CryEngine |
| Graphics | Vulkan, OpenGL and DirectX APIs, Blender, Photoshop |
| Embedded devices | Arduino boards, car electronics, routers, medical devices |

__The language of game engines:__ A game running at 60 frames per second has about 16.6 milliseconds to read input, run physics, update every character and draw the whole scene, again and again. Unexpected pauses (like a garbage collector kicking in) cause visible stutters, and memory layout has a direct impact on speed. That is why almost every major game engine is written in C++. __Unreal Engine__ is written in C++, and when you write gameplay code for it (besides Blueprints, its visual scripting system), you write C++.

__C vs C++ at a glance:__

| | C | C++ |
|---|---|---|
| Paradigm | Procedural | Multi-paradigm: procedural, object-oriented, generic, functional |
| Organizing code | Functions and structs | Classes, namespaces, templates |
| Strings | Arrays of `char` ending in `'\0'` | `std::string` (plus C strings for compatibility) |
| Memory management | Manual: `malloc` and `free` | Automatic with RAII and smart pointers (manual is possible) |
| Generic code | Macros and `void*` | Templates |
| Error handling | Return codes | Exceptions (plus return codes, `std::optional`, `std::expected`) |
| Standard library | Small | Large: containers, algorithms, threads, file system and more |
| File extensions | `.c` and `.h` | `.cpp` (also `.cc`, `.cxx`) and `.h` / `.hpp` |
| Typical uses | Kernels, embedded, drivers, libraries | Games, engines, browsers, desktop apps, high-performance systems |

__An honest warning:__ C and C++ trust you. If you read past the end of an array or use memory you already released, the language won't stop you, and the result is __undefined behavior__: the program might crash, print garbage, or (worst of all) seem to work fine until it doesn't. This tutorial will point out these traps as they appear, and show the tools (compiler warnings and sanitizers) that catch most of them for you.

Ps. If you want to experiment before installing anything, you can use an online compiler such as __Compiler Explorer (godbolt.org)__ or __OnlineGDB (onlinegdb.com)__. In OnlineGDB, select "C" or "C++" in the language dropdown, type your code and click "Run". In Compiler Explorer, choose the language, type your code and open an execution pane to see the program's output (it can also show the machine code generated for each line, which is a great way to learn).

---

### 2. Setting up your machine: compilers, editors and your first Hello World

In JavaScript, you need a "runner" (a browser or Node.js) to execute your code. In C and C++, what you need is a __compiler toolchain__: a compiler that translates your code, plus a __linker__ that glues the pieces together into an executable. Once compiled, the executable runs on its own, without any runner. There are three major compilers, and all of them are free:

| Compiler | Platforms | Command for C | Command for C++ |
|---|---|---|---|
| __GCC__ (GNU Compiler Collection) | Linux, Windows (via MinGW-w64), macOS | `gcc` | `g++` |
| __Clang__ (LLVM project) | macOS (default), Linux, Windows | `clang` | `clang++` |
| __MSVC__ (Microsoft Visual C++) | Windows, through Visual Studio | `cl` | `cl` |

Ps. Unreal Engine uses MSVC on Windows and Clang on macOS and Linux, but the C and C++ you'll learn here are the same with any of them.

1. __Installing a compiler on Windows__

__Option A - Visual Studio Community (recommended if you are heading to Unreal Engine):__ Download the free __Visual Studio Community__ edition from __visualstudio.microsoft.com__ (Visual Studio, not Visual Studio Code). During the installation, select the workload __"Desktop development with C++"__. It also includes the __"C++ CMake tools for Windows"__, which let Visual Studio open CMake projects directly, like the game in Chapter 23. When you get to Unreal Engine, you'll also add the __"Game development with C++"__ workload, since Unreal on Windows requires Visual Studio's compiler. Unreal's documentation (page "Setting Up Visual Studio") lists the exact version each engine release expects.

To compile from the command line with MSVC, open the __"Developer PowerShell for VS"__ (or "Developer Command Prompt for VS") from the Start menu. A regular terminal doesn't know where `cl` is. You can also create a "Console App" project inside Visual Studio and press `Ctrl + F5` to build and run it.

__Option B - GCC or Clang (lightweight, same commands as Linux and macOS):__ The quickest way is through __winget__, the package manager that comes with Windows. Open a terminal and run:

```bash
winget install MartinStorsjo.LLVM-MinGW.UCRT
```

This installs Clang along with `gcc` and `g++` commands that point to it. Another popular choice is __MSYS2__ (__msys2.org__): install it, open the "MSYS2 UCRT64" terminal and run `pacman -S mingw-w64-ucrt-x86_64-gcc`, then add `C:\msys64\ucrt64\bin` to your PATH. Either way, close and reopen your terminal after installing so the new commands are found.

2. __Installing a compiler on macOS__

Open the Terminal and run:

```bash
xcode-select --install
```

This installs Apple's command line tools, including Clang. On macOS, the `gcc` and `g++` commands are aliases to Clang, so all the commands in this tutorial work as they are. If you plan to use Unreal Engine on a Mac, you'll need the full __Xcode__ app from the App Store.

3. __Installing a compiler on Linux__

Use your distribution's package manager:

```bash
# Ubuntu, Debian and derivatives
sudo apt update && sudo apt install build-essential gdb cmake

# Fedora
sudo dnf install gcc gcc-c++ gdb cmake

# Arch Linux
sudo pacman -S base-devel gdb cmake
```

4. __Checking the installation__

Open a new terminal and ask each tool for its version. If you see a version number instead of a "command not found" error, you're ready:

```bash
gcc --version
g++ --version
clang --version   # if you installed Clang
cl                # MSVC, only inside the Developer PowerShell / Command Prompt
```

5. __Installing Visual Studio Code and essential extensions__

__Visual Studio Code__ (__code.visualstudio.com__) is a lightweight editor that works well with every compiler above. Useful extensions:

__C/C++ (by Microsoft):__ Adds IntelliSense (autocomplete, go to definition, error squiggles) and debugging support. The __C/C++ Extension Pack__ installs it together with other helpful extensions.

__CMake Tools (by Microsoft):__ Integrates CMake, the most popular build system for C and C++ projects (covered in Chapter 10), with buttons to configure, build and run.

__clangd (by LLVM):__ An alternative to Microsoft's IntelliSense that many developers find faster and more accurate. If you install it, disable IntelliSense from the C/C++ extension (the clangd extension offers to do it for you) so they don't compete.

__Code Spell Checker (by Street Side Software):__ Highlights spelling mistakes in comments, strings and names.

Ps. Full IDEs (Integrated Development Environments) are also very popular for C++: __Visual Studio__ on Windows, __Xcode__ on macOS, and JetBrains __CLion__ and __Rider__ (Rider has great Unreal Engine support). They bundle the editor, build system and debugger in one place.

6. __Your first program in C__

Create a folder for your experiments, open it in VS Code, and create a file named __hello.c__:

```c
#include <stdio.h>

int main(void) {
    printf("Hello, World!\n");
    return 0;
}
```

Line by line: `#include <stdio.h>` brings in the declarations of the standard input/output functions, like `printf`. `int main(void)` is the __entry point__: every C and C++ program starts running at the `main` function. `printf` prints text, and `\n` means "new line". Finally, `return 0;` tells the operating system that the program finished successfully. Now compile and run it from the terminal, inside the folder where the file is:

```bash
gcc hello.c -o hello       # compile: creates "hello" (or "hello.exe" on Windows)
./hello                    # run it on Linux, macOS or Git Bash
.\hello.exe                # run it on Windows PowerShell
```

You should see `Hello, World!` printed in the terminal. The `-o hello` option names the output file. Without it, the compiler picks a default name (`a.out`, or `a.exe` on Windows). With MSVC, the command is simply `cl hello.c`, which creates `hello.exe`.

7. __Your first program in C++__

Now create __hello.cpp__:

```cpp
#include <iostream>

int main() {
    std::cout << "Hello, World!\n";
    return 0;
}
```

The idea is the same, but C++ uses the `<iostream>` library: `std::cout` is the "character output" stream, and `<<` sends text into it. Compile it with the C++ compiler (`g++`, not `gcc`), so the C++ standard library is linked automatically:

```bash
g++ hello.cpp -o hello
./hello
```

With MSVC, use `cl /EHsc hello.cpp` (the `/EHsc` option enables standard C++ exception handling, which you'll want in every C++ program built with `cl`).

8. __Compiler options worth knowing from day one__

Compilers accept options (also called "flags") that change how they work. The most important ones for learning are the __warning__ flags: they make the compiler point out code that is valid but probably wrong. Get used to compiling with them all the time:

| What it does | GCC / Clang | MSVC |
|---|---|---|
| Choose the language version | `-std=c17`, `-std=c++20`, `-std=c++23` | `/std:c17`, `/std:c++20`, `/std:c++latest` |
| Enable the most useful warnings | `-Wall -Wextra` | `/W4` |
| Warn about non-standard code | `-Wpedantic` | `/permissive-` |
| Add debug information (for the debugger) | `-g` | `/Zi` |
| Optimize for speed | `-O2` | `/O2` |
| Detect memory errors while running | `-fsanitize=address,undefined` | `/fsanitize=address` |
| Name the output file | `-o name` | `/Fe:name.exe` |

A good default command for the examples in this tutorial is:

```bash
gcc -std=c17 -Wall -Wextra -g main.c -o main          # C
g++ -std=c++20 -Wall -Wextra -g main.cpp -o main      # C++
```

Ps. Chapter 22 uses some C++23 features. For those examples, use `-std=c++23` with a recent compiler (or `/std:c++latest` with MSVC).

9. __Building with a keyboard shortcut in VS Code__

Typing the compile command every time gets old quickly. In VS Code, you can create a folder named __.vscode__ in your project, with a file named __tasks.json__ inside it:

```json
{
  "version": "2.0.0",
  "tasks": [
    {
      "label": "Build active C++ file",
      "type": "shell",
      "command": "g++",
      "args": [
        "-std=c++20", "-Wall", "-Wextra", "-g",
        "${file}",
        "-o", "${fileDirname}/${fileBasenameNoExtension}"
      ],
      "group": { "kind": "build", "isDefault": true },
      "problemMatcher": ["$gcc"]
    }
  ]
}
```

Now, with a `.cpp` file open, press `Ctrl + Shift + B` (`Cmd + Shift + B` on macOS) to compile it. Errors and warnings show up in the "Problems" panel. To __debug__ (pause the program on a line, inspect variables, go step by step), open the "Run and Debug" panel, click "create a launch.json file" and pick the C++ debugger offered by the C/C++ extension (GDB/LLDB, or the Windows debugger for MSVC).

__The exit code:__ Remember the `return 0;` at the end of `main`? That number is the program's __exit code__, and 0 means success. Scripts and tools use it to know if a program worked. You can check it right after running a program, with `echo $?` on Linux, macOS and Git Bash, or `$LASTEXITCODE` on PowerShell. The `<stdlib.h>` header also defines the names `EXIT_SUCCESS` and `EXIT_FAILURE`, if you prefer them over raw numbers.

---

### 3. Programming fundamentals (C)

A program is a list of instructions that the computer executes in order, from top to bottom, unless something (a condition, a loop, a function call) changes that flow. Let's look at the anatomy of a C program in more detail:

```c
/* This is a block comment.
   It can span several lines. */

// This is a line comment (allowed since C99)

#include <stdio.h>   // 1. Preprocessor directive: brings in declarations from a header file

int main(void) {     // 2. The main function: where the program starts
    int lives = 3;   // 3. A statement: declares a variable. Statements end with ;

    printf("You have %d lives\n", lives);   // 4. A function call

    return 0;        // 5. Ends main and reports success to the operating system
}                    // Curly braces { } group statements into a block
```

A few rules to keep in mind from the start:

* C is __case-sensitive__: `lives`, `Lives` and `LIVES` are three different names.
* Every statement ends with a semicolon `;`. Forgetting one is the most common beginner error.
* Whitespace and indentation don't matter to the compiler, but they matter a lot to humans. Indent the contents of every block.
* Names (identifiers) can contain letters, digits and underscores, but can't start with a digit or be a keyword (like `int`, `return` or `while`).

__Printing output with printf:__ `printf` ("print formatted") prints text, and replaces each __format specifier__ (the parts starting with `%`) with the next value you pass to it:

```c
#include <stdio.h>

int main(void) {
    int level = 7;
    double speed = 4.5;
    char grade = 'A';
    const char *name = "Ada";

    printf("Player: %s\n", name);                 // %s -> text (a string)
    printf("Level %d, grade %c\n", level, grade); // %d -> integer, %c -> one character
    printf("Speed: %f\n", speed);                 // %f -> decimal number: 4.500000
    printf("Speed: %.1f\n", speed);               // %.1f -> one decimal place: 4.5
    printf("Tab\tseparated, \"quoted\" and a backslash: \\\n");
    printf("100%% done\n");                       // %% prints a literal %
    return 0;
}
```

The `\n`, `\t`, `\"` and `\\` are __escape sequences__: they represent a new line, a tab, a double quote and a backslash, characters that would be hard (or impossible) to type directly inside a string.

__Reading input with scanf:__ `scanf` does the opposite of `printf`: it reads values typed by the user. Notice the `&` before the variable name. It gives `scanf` the __address__ of the variable, so it can write into it (this will make complete sense in Chapter 7, about pointers):

```c
#include <stdio.h>

int main(void) {
    int age = 0;

    printf("How old are you? ");
    if (scanf("%d", &age) != 1) {        // scanf returns how many values it read
        printf("That's not a number!\n");
        return 1;                        // a non-zero exit code signals an error
    }

    printf("In 10 years you'll be %d.\n", age + 10);
    return 0;
}
```

Ps. Always check what `scanf` returns: if the user types letters instead of a number, nothing is stored in the variable. To read whole lines of text, `fgets` is safer than `scanf` (we'll see it in Chapter 7).

__Three kinds of errors:__ As a C or C++ programmer, you'll meet three kinds of errors, and the earlier an error is caught, the cheaper it is to fix:

| Kind | When it happens | Example |
|---|---|---|
| __Compile-time error__ | The compiler can't understand your code, so no executable is created | Missing `;`, misspelled name, wrong type |
| __Runtime error__ | The program compiles, but crashes or misbehaves while running | Dividing by zero, using invalid memory |
| __Logic error__ | The program runs fine, but does the wrong thing | Using `<` where you meant `<=` |

When the compiler reports errors, __always start with the first one__. A single missing semicolon can generate a dozen confusing errors after it, and they all disappear once the first one is fixed. Compiler messages include the file name, line and column, like `hello.c:5:5: error: expected ';' before 'return'`.

__How a program runs:__ When you run an executable, the operating system loads it into memory and calls `main`. The statements inside `main` run one after the other, and when `main` returns, the program ends, handing its exit code back to the operating system:

```mermaid
---
config:
  flowchart:
    wrappingWidth: 1000
---
flowchart LR
    A["You run<br/>./hello"] --> B["The OS loads the<br/>program into memory"]
    B --> C["main() starts"]
    C --> D["Statements run<br/>top to bottom"]
    D --> E["return 0;"]
    E --> F["The OS receives<br/>the exit code"]
```

---

### 4. Variables, data types and operators (C)

A variable is a named piece of memory that holds a value. In C, every variable has a __type__ that is fixed when it is declared. The type tells the compiler how much memory to reserve and how to interpret the bits stored there:

```c
#include <stdio.h>

int main(void) {
    int score;          // declaration: reserves memory for an int
    score = 100;        // assignment: stores a value in it
    int lives = 3;      // declaration + initialization (preferred)
    lives = lives - 1;  // variables can change

    printf("Score: %d, lives: %d\n", score, lives);
    return 0;
}
```

__Always initialize your variables.__ A local variable that was declared but never assigned doesn't start at zero: it contains whatever bits happened to be in that piece of memory ("garbage"), and reading it is undefined behavior. Compiling with `-Wall` warns about most of these cases.

__Fundamental types:__ The sizes below are the typical ones on 64-bit Windows, Linux and macOS. The C standard only guarantees minimum sizes, which is why `sizeof` exists:

| Type | Typical size | Holds | printf specifier |
|---|---|---|---|
| `char` | 1 byte | One character (or a small number) | `%c` (as a character), `%d` (as a number) |
| `short` | 2 bytes | Integer, -32,768 to 32,767 | `%hd` |
| `int` | 4 bytes | Integer, about -2.1 to 2.1 billion | `%d` |
| `long` | 4 bytes on Windows, 8 bytes on Linux/macOS | Integer | `%ld` |
| `long long` | 8 bytes | Integer, about ±9.2 quintillion | `%lld` |
| `float` | 4 bytes | Decimal number, about 7 significant digits | `%f` |
| `double` | 8 bytes | Decimal number, about 15 significant digits | `%f` (printf), `%lf` (scanf) |
| `bool` | 1 byte | `true` or `false` (needs `<stdbool.h>` before C23) | `%d` |

```c
#include <stdbool.h>
#include <stdio.h>

int main(void) {
    printf("char:      %zu byte(s)\n", sizeof(char));    // %zu prints a size_t,
    printf("int:       %zu byte(s)\n", sizeof(int));     // the type sizeof returns
    printf("long long: %zu byte(s)\n", sizeof(long long));
    printf("float:     %zu byte(s)\n", sizeof(float));
    printf("double:    %zu byte(s)\n", sizeof(double));
    printf("bool:      %zu byte(s)\n", sizeof(bool));

    bool isGameOver = false;
    printf("isGameOver = %d\n", isGameOver);   // prints 0 (false) or 1 (true)
    return 0;
}
```

__Signed and unsigned:__ Integer types are `signed` by default (they can hold negative values). Adding `unsigned` uses the same bits only for zero and positive values, doubling the maximum. Be careful with two traps: when an `unsigned` value goes below zero it __wraps around__ to a huge number, and when a `signed` value goes past its maximum (__overflow__), it is undefined behavior.

```c
#include <limits.h>
#include <stdio.h>

int main(void) {
    unsigned int coins = 0;
    coins = coins - 1;                      // wraps around!
    printf("coins = %u\n", coins);          // 4294967295, not -1

    printf("INT_MAX = %d\n", INT_MAX);      // the largest int: 2147483647
    // int boom = INT_MAX + 1;              // signed overflow: undefined behavior
    return 0;
}
```

__Fixed-width integers:__ Since the size of `int` and `long` can change between platforms, the `<stdint.h>` header offers types with an exact size: `int8_t`, `int16_t`, `int32_t`, `int64_t` and their unsigned versions `uint8_t`, `uint16_t`, `uint32_t`, `uint64_t`. Use them when the exact size matters (file formats, network data, saving games).

__Constants and literals:__ A __literal__ is a value written directly in the code. Its form defines its type: `42` is an `int`, `42u` is `unsigned`, `42LL` is a `long long`, `3.14` is a `double`, `3.14f` is a `float`, `'A'` is a character, `"text"` is a string and `0xFF` is an integer written in hexadecimal. To create a variable that can't be changed, use `const`. Older C code also uses `#define` for constants, a preprocessor feature we'll explore in Chapter 10:

```c
#include <stdio.h>

#define MAX_PLAYERS 4          // preprocessor constant: text replacement, no type

int main(void) {
    const double GRAVITY = 9.81;   // typed constant: can't be changed after this line
    // GRAVITY = 10.0;             // error: assignment of read-only variable

    char letter = 'A';
    printf("'%c' is stored as the number %d\n", letter, letter);  // 'A' is 65 (ASCII)
    printf("'%c' + 1 = '%c'\n", letter, letter + 1);              // characters are numbers!
    printf("Up to %d players, gravity %.2f\n", MAX_PLAYERS, GRAVITY);
    return 0;
}
```

__Arithmetic operators:__ `+`, `-`, `*`, `/` and `%` (remainder of a division). The most important detail: __dividing two integers produces an integer__, discarding the decimal part.

```c
#include <stdio.h>

int main(void) {
    int a = 7, b = 2;

    printf("%d / %d = %d\n", a, b, a / b);        // 3, not 3.5!
    printf("%d %% %d = %d\n", a, b, a % b);       // 1 (the remainder)
    printf("7.0 / 2 = %.1f\n", 7.0 / 2);          // 3.5: one side is a double
    printf("(double)a / b = %.1f\n", (double)a / b);  // 3.5: explicit conversion (a "cast")

    int health = 100;
    health -= 30;     // same as: health = health - 30;  (also +=, *=, /=, %=)
    health++;         // increment: health = health + 1;  (also health--)
    printf("health = %d\n", health);              // 71

    int x = 5;
    int y = x++;      // postfix: y gets the OLD value (5), then x becomes 6
    int z = ++x;      // prefix: x becomes 7 first, then z gets the NEW value (7)
    printf("x=%d y=%d z=%d\n", x, y, z);
    return 0;
}
```

The `%` operator is surprisingly useful: `n % 2 == 0` checks if a number is even, and `index % size` makes a value "wrap around" (handy to cycle through animation frames, for example).

__Comparison and logical operators:__ Comparisons (`==`, `!=`, `<`, `>`, `<=`, `>=`) produce `1` for true or `0` for false. Logical operators combine them: `&&` (and), `||` (or) and `!` (not). Both `&&` and `||` __short-circuit__: if the left side already decides the result, the right side is not evaluated.

```c
#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int health = 40;
    bool hasShield = true;

    bool inDanger = health < 50 && !hasShield;       // false: we have a shield
    bool canFight = health > 0 || hasShield;         // true
    printf("inDanger=%d canFight=%d\n", inDanger, canFight);

    int divisor = 0;
    // Safe: if divisor is 0, the division on the right is never evaluated
    if (divisor != 0 && 10 / divisor > 2) {
        printf("big result\n");
    }
    return 0;
}
```

__Bitwise operators:__ These work on the individual bits of integers: `&` (and), `|` (or), `^` (xor), `~` (not), `<<` (shift left) and `>>` (shift right). A classic use in games is storing many on/off flags in a single integer:

```c
#include <stdio.h>

#define ABILITY_JUMP   (1u << 0)   // binary 0001
#define ABILITY_SWIM   (1u << 1)   // binary 0010
#define ABILITY_FLY    (1u << 2)   // binary 0100

int main(void) {
    unsigned int abilities = 0;

    abilities |= ABILITY_JUMP;            // turn a flag on
    abilities |= ABILITY_FLY;
    abilities &= ~ABILITY_FLY;            // turn a flag off
    abilities ^= ABILITY_SWIM;            // toggle a flag

    if (abilities & ABILITY_SWIM) {       // check a flag
        printf("Can swim!\n");
    }
    printf("abilities = %u\n", abilities);   // 3 (binary 0011: jump + swim)
    return 0;
}
```

__Operator precedence:__ Just like in math, `*` and `/` are evaluated before `+` and `-`, and comparisons come before `&&` and `||`. C has many precedence levels, and nobody remembers all of them. When in doubt, __use parentheses__: `(a + b) * c` is clearer than relying on rules.

__Type conversions:__ When you mix types in an expression, C converts the "smaller" type to the "bigger" one (an `int` plus a `double` becomes a `double`). When you assign a value to a smaller type, information can be lost silently: assigning `3.99` to an `int` stores `3` (it truncates, it doesn't round). To make conversions explicit, use a __cast__: `(int)3.99` or `(double)count`.

__Floating-point numbers are approximations:__ Numbers like `0.1` can't be represented exactly in binary, so small errors appear. Never compare floating-point results with `==`. Instead, check if they are "close enough":

```c
#include <math.h>
#include <stdio.h>

int main(void) {
    double result = 0.1 + 0.2;
    printf("%.17f\n", result);                       // 0.30000000000000004
    printf("== 0.3? %d\n", result == 0.3);           // 0 (false!)
    printf("close? %d\n", fabs(result - 0.3) < 1e-9); // 1 (true)
    return 0;
}
```

Ps. On Linux, programs that use `<math.h>` functions may need the `-lm` option at the end of the compile command (for example `gcc main.c -o main -lm`) to link the math library.

> __Unreal Engine connection:__ Unreal defines its own fixed-width integer names: `int32`, `uint8`, `int64` and so on, and you'll use them all the time (`int32 Health = 100;`). Bit flags like the ones above are also common, for example in collision channels and gameplay tags.

---

### 5. Conditionals and loops (C)

__if, else if and else:__ Run a block of code only when a condition is true:

```c
#include <stdio.h>

int main(void) {
    int health = 35;

    if (health <= 0) {
        printf("Game over\n");
    } else if (health < 50) {
        printf("Warning: low health!\n");
    } else {
        printf("You're doing fine\n");
    }
    return 0;
}
```

In C, any value is accepted as a condition: __0 means false, and anything else means true__. That's why `if (lives)` is the same as `if (lives != 0)`. Watch out for one of the most famous bugs in C: writing `if (x = 5)` (assignment) instead of `if (x == 5)` (comparison). The first one stores 5 in `x` and is always true! Compiling with `-Wall` warns you about it. Also, always use braces, even for one-line blocks: it prevents bugs when someone adds a second line later.

__The ternary operator:__ A compact `if/else` that produces a value: `condition ? valueIfTrue : valueIfFalse`.

```c
#include <stdio.h>

int main(void) {
    int score = 72;
    const char *result = score >= 60 ? "passed" : "failed";
    printf("You %s!\n", result);
    return 0;
}
```

__switch:__ Compares one integer value (including `char` and enums) against several constant cases. Each case needs a `break`, otherwise execution "falls through" into the next case. That's sometimes useful on purpose, like grouping cases:

```c
#include <stdio.h>

int main(void) {
    char key = 'w';

    switch (key) {
        case 'w':
        case 'W':                  // falls through: 'w' and 'W' do the same thing
            printf("Move up\n");
            break;
        case 's':
            printf("Move down\n");
            break;
        case 'q':
            printf("Quit\n");
            break;
        default:                   // runs when no case matches
            printf("Unknown key\n");
            break;
    }
    return 0;
}
```

Ps. `switch` doesn't work with strings in C (or C++). For strings, use a chain of `if/else if` with the `strcmp` function from Chapter 7.

__while:__ Repeats a block while a condition is true. The condition is checked __before__ each repetition, so the block may never run:

```c
#include <stdio.h>

int main(void) {
    int countdown = 3;
    while (countdown > 0) {
        printf("%d...\n", countdown);
        countdown--;
    }
    printf("Go!\n");
    return 0;
}
```

__do-while:__ Same idea, but the condition is checked __after__ each repetition, so the block always runs at least once. It's perfect for menus:

```c
#include <stdio.h>

int main(void) {
    int option = 0;
    do {
        printf("1) Play  2) Options  3) Quit\nChoose: ");
        if (scanf("%d", &option) != 1) {
            break;                      // not a number (or no more input): leave
        }
    } while (option != 3);
    printf("Bye!\n");
    return 0;
}
```

__for:__ The most common loop when you know how many times to repeat. It packs the three parts of a counting loop into one line:

```c
#include <stdio.h>

int main(void) {
    //   start      condition  step
    for (int i = 1; i <= 5; i++) {
        printf("Wave %d incoming!\n", i);
    }
    return 0;
}
```

```mermaid
---
config:
  flowchart:
    wrappingWidth: 1000
---
flowchart TD
    A["Start: int i = 1"] --> B{"Condition:<br/>i <= 5 ?"}
    B -- true --> C["Run the loop body"]
    C --> D["Step: i++"]
    D --> B
    B -- false --> E["Continue after the loop"]
```

__break and continue:__ `break` exits the loop immediately, and `continue` skips the rest of the current repetition and jumps to the next one:

```c
#include <stdio.h>

int main(void) {
    for (int i = 1; i <= 10; i++) {
        if (i % 2 == 0) {
            continue;          // skip even numbers
        }
        if (i > 7) {
            break;             // stop completely after 7
        }
        printf("%d ", i);      // prints: 1 3 5 7
    }
    printf("\n");
    return 0;
}
```

__Nested loops:__ A loop inside another loop. The inner loop runs completely for each repetition of the outer one, which is exactly what you need to walk through rows and columns, like the tiles of a game map:

```c
#include <stdio.h>

int main(void) {
    int width = 8, height = 4;

    for (int y = 0; y < height; y++) {          // each row...
        for (int x = 0; x < width; x++) {       // ...each column of that row
            int isBorder = y == 0 || y == height - 1 || x == 0 || x == width - 1;
            printf("%c", isBorder ? '#' : '.');
        }
        printf("\n");
    }
    return 0;
}
```

Output:

```
########
#......#
#......#
########
```

__Putting it together: guess the number.__ Here is a tiny complete game using what we've seen so far. `rand()` returns a pseudo-random number, and `srand(time(NULL))` "seeds" it with the current time so each run is different:

```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    srand((unsigned int)time(NULL));
    int secret = rand() % 100 + 1;     // a number from 1 to 100
    int guess = 0;
    int attempts = 0;

    printf("I'm thinking of a number between 1 and 100.\n");
    while (guess != secret) {
        printf("Your guess: ");
        if (scanf("%d", &guess) != 1) {
            printf("\nNo more input, bye!\n");
            return 1;
        }
        attempts++;

        if (guess < secret) {
            printf("Higher!\n");
        } else if (guess > secret) {
            printf("Lower!\n");
        }
    }
    printf("Correct! You got it in %d attempts.\n", attempts);
    return 0;
}
```

__The game loop:__ Every video game, from the simplest to the biggest Unreal Engine title, runs on an infinite loop called the __game loop__. Each repetition is one __frame__: read the player's input, update the game world, and draw the result. It keeps going until the player quits. In C, an intentionally infinite loop is written as `while (1)` or `for (;;)`, with a `break` (or `return`) to exit. We'll build one in the final chapter.

```mermaid
---
config:
  flowchart:
    wrappingWidth: 1000
---
flowchart LR
    A["Process input"] --> B["Update the world<br/>(movement, AI, collisions)"]
    B --> C["Render<br/>(draw the frame)"]
    C --> D{"Quit?"}
    D -- No --> A
    D -- Yes --> E["Clean up<br/>and exit"]
```

---

### 6. Functions, scope and recursion (C)

A function is a named block of code that performs one task. Functions let you avoid repeating code, give names to ideas (`calculateDamage` explains itself) and split a big problem into small pieces that are easy to understand and test.

```c
#include <stdio.h>

// return type, name, parameters
int add(int a, int b) {
    return a + b;          // sends a value back to the caller
}

// void: this function doesn't return anything
void printBanner(void) {
    printf("=== DUNGEON ===\n");
}

int main(void) {
    printBanner();
    int total = add(10, 32);   // 10 and 32 are the "arguments"
    printf("Total: %d\n", total);
    return 0;
}
```

__Declarations (prototypes) and definitions:__ The C compiler reads your file from top to bottom, so a function must be known before it is called. If you want to write `main` first (many people prefer reading the "big picture" first), declare the functions at the top with a __prototype__, which is the function's signature followed by a semicolon. The __definition__ (the body) can come later:

```c
#include <stdio.h>

double average(int a, int b);       // prototype (declaration)

int main(void) {
    printf("%.1f\n", average(3, 4)); // OK: the compiler already knows average()
    return 0;
}

double average(int a, int b) {      // definition
    return (a + b) / 2.0;
}
```

Prototypes are also how functions are shared between files, through header files (Chapter 10).

__Arguments are passed by value:__ When you call a function, it receives a __copy__ of each argument. Changing a parameter inside the function doesn't affect the caller's variable:

```c
#include <stdio.h>

void tryToHeal(int health) {
    health = 100;                                // changes only the local copy
    printf("Inside the function: %d\n", health); // 100
}

int main(void) {
    int health = 20;
    tryToHeal(health);
    printf("Back in main: %d\n", health);       // still 20!
    return 0;
}
```

To let a function change the caller's variable, we either return the new value (`health = heal(health);`) or pass a pointer to the variable, which is the topic of Chapter 7.

__Scope:__ A variable's __scope__ is the region of the code where its name can be used. Variables declared inside a block `{ }` (including function parameters) have __block scope__: they exist only inside that block. Variables declared outside of any function have __file scope__ (they are "global") and can be used anywhere in the file after their declaration.

```c
#include <stdio.h>

int globalScore = 0;              // file scope: visible to all functions below

void addPoints(int points) {
    globalScore += points;
}

int main(void) {
    for (int i = 0; i < 3; i++) { // i exists only inside the for loop
        addPoints(10);
    }
    // printf("%d", i);           // error: 'i' undeclared here

    int x = 1;
    {
        int x = 2;                // "shadows" the outer x inside this block
        printf("inner x = %d\n", x);   // 2
    }
    printf("outer x = %d\n", x);       // 1
    printf("score = %d\n", globalScore);
    return 0;
}
```

Global variables are convenient but dangerous in bigger programs: any function can change them, so when their value is wrong, it's hard to find out who changed it. Prefer passing values as parameters and returning results.

__Static local variables:__ A normal local variable is created when the function starts and destroyed when it returns. A `static` local variable is created only once and __keeps its value between calls__, while still being visible only inside its function:

```c
#include <stdio.h>

int nextId(void) {
    static int counter = 0;   // initialized only once, survives between calls
    counter++;
    return counter;
}

int main(void) {
    printf("%d\n", nextId());  // 1
    printf("%d\n", nextId());  // 2
    printf("%d\n", nextId());  // 3
    return 0;
}
```

__Recursion:__ A function that calls itself is __recursive__. Every recursive function needs a __base case__ (when to stop) and a __recursive case__ that moves closer to the base case. The classic example is the factorial (`4! = 4 × 3 × 2 × 1`):

```c
#include <stdio.h>

long long factorial(int n) {
    if (n <= 1) {
        return 1;                    // base case: stops the recursion
    }
    return n * factorial(n - 1);     // recursive case: a smaller problem
}

int main(void) {
    for (int i = 1; i <= 5; i++) {
        printf("%d! = %lld\n", i, factorial(i));
    }
    return 0;
}
```

Each call gets its own copy of `n`, stored in a new __stack frame__ (a slice of memory for that call). The frames pile up until the base case is reached, then they are resolved in reverse order:

```mermaid
---
config:
  flowchart:
    wrappingWidth: 1000
---
flowchart TD
    A["factorial(4)<br/>waits for 4 * factorial(3)"] -->|calls| B["factorial(3)<br/>waits for 3 * factorial(2)"]
    B -->|calls| C["factorial(2)<br/>waits for 2 * factorial(1)"]
    C -->|calls| D["factorial(1)<br/>base case: returns 1"]
    D -.->|returns 1| C
    C -.->|returns 2| B
    B -.->|returns 6| A
    A -.->|returns 24| E["main receives 24"]
```

If a recursion never reaches its base case (or goes too deep), the stack runs out of space and the program crashes with a __stack overflow__. Any recursive function can also be written with a loop, which is often faster. Recursion shines when the problem itself is recursive: exploring a maze, flood-filling an area of a map, or walking through a tree of game objects.

__The standard library:__ C comes with a small library of ready-made functions. Some headers you'll use often:

| Header | Useful functions |
|---|---|
| `<stdio.h>` | `printf`, `scanf`, `fgets`, `fopen`, `fclose` |
| `<stdlib.h>` | `malloc`, `free`, `rand`, `srand`, `abs`, `exit` |
| `<string.h>` | `strlen`, `strcmp`, `strcpy`, `memcpy`, `memset` |
| `<math.h>` | `sqrt`, `pow`, `sin`, `cos`, `fabs`, `floor` |
| `<ctype.h>` | `toupper`, `tolower`, `isdigit`, `isalpha` |
| `<time.h>` | `time`, `clock` |

> __Unreal Engine connection:__ Unreal has its own math library with functions like `FMath::Sqrt`, `FMath::Clamp` and `FMath::RandRange`. You'll recognize the patterns from the C library, grouped as static functions of the `FMath` struct.

---

### 7. Arrays, strings and pointers (C)

__Arrays:__ An array stores a fixed number of values of the same type, one after the other in memory. Elements are accessed by their __index__, which starts at 0:

```c
#include <stdio.h>

int main(void) {
    int scores[5] = {90, 75, 60, 88, 100};

    printf("First: %d, last: %d\n", scores[0], scores[4]);
    scores[2] = 65;                                     // change an element

    size_t count = sizeof(scores) / sizeof(scores[0]);  // total bytes / bytes per element = 5
    int total = 0;
    for (size_t i = 0; i < count; i++) {
        total += scores[i];
    }
    printf("Average: %.1f\n", (double)total / count);

    int zeros[10] = {0};       // a common trick: all 10 elements start at 0
    printf("zeros[9] = %d\n", zeros[9]);
    return 0;
}
```

__C doesn't check array bounds.__ Reading `scores[5]` or `scores[-1]` compiles without complaint, but it accesses memory that doesn't belong to the array. That's undefined behavior, and one of the most common sources of bugs and security holes in C programs. It's always your job to keep indexes inside `0` to `size - 1`.

__Two-dimensional arrays:__ An array of arrays, perfect for grids like a game map. `map[y][x]` means "row y, column x":

```c
#include <stdio.h>

#define MAP_HEIGHT 4
#define MAP_WIDTH 9      // 8 visible characters + 1 for the '\0' that ends each string

int main(void) {
    char map[MAP_HEIGHT][MAP_WIDTH] = {
        "########",
        "#@...$.#",
        "#..#...#",
        "########",
    };

    map[1][5] = '.';      // the player picked up the gem ($) at row 1, column 5

    for (int y = 0; y < MAP_HEIGHT; y++) {
        printf("%s\n", map[y]);   // each row is a string
    }
    return 0;
}
```

__Passing arrays to functions:__ When you pass an array to a function, C doesn't copy it. Instead, the function receives the address of its first element. That's efficient, but it means the function __can't know the array's size__, so you have to pass the size as another parameter (and since the function works with the original array, it can modify it):

```c
#include <stdio.h>

int sum(const int values[], size_t count) {   // const: promises not to modify the array
    int total = 0;
    for (size_t i = 0; i < count; i++) {
        total += values[i];
    }
    return total;
}

void doubleAll(int values[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        values[i] *= 2;                       // modifies the caller's array!
    }
}

int main(void) {
    int damage[] = {10, 20, 30};              // the size (3) is deduced from the values
    doubleAll(damage, 3);
    printf("Total damage: %d\n", sum(damage, 3));   // 120
    return 0;
}
```

__Strings:__ C has no string type. A string is an array of `char` that ends with the special character `'\0'` (the __null terminator__, a byte with value 0). All string functions rely on that terminator to know where the text ends. The `<string.h>` header provides functions to work with them:

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char name[] = "Ada";                    // {'A', 'd', 'a', '\0'}: 4 bytes
    printf("'%s' has %zu letters but uses %zu bytes\n", name, strlen(name), sizeof(name));

    // Never compare strings with ==: that compares addresses, not text
    if (strcmp(name, "Ada") == 0) {         // strcmp returns 0 when they are equal
        printf("Names match\n");
    }

    // Building strings safely: snprintf never writes past the size you give it
    char greeting[32];
    snprintf(greeting, sizeof(greeting), "Hello, %s! You are level %d.", name, 7);
    printf("%s\n", greeting);

    // Copying: strcpy doesn't check sizes, so prefer snprintf (or strncpy, carefully)
    char copy[16];
    snprintf(copy, sizeof(copy), "%s", name);
    printf("Copy: %s\n", copy);
    return 0;
}
```

Ps. The functions `strcpy`, `strcat` and `gets` don't know how big the destination is, so they happily write past the end of the array (a __buffer overflow__). `gets` was so dangerous that it was removed from the language. Prefer `snprintf` and `fgets`, which take the destination size.

__Reading a line of text:__ `fgets` reads a whole line (including spaces) and never writes more than the size you give it. It keeps the `'\n'` from the Enter key, which you usually want to remove:

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char heroName[32];

    printf("Name your hero: ");
    if (fgets(heroName, sizeof(heroName), stdin) != NULL) {
        heroName[strcspn(heroName, "\n")] = '\0';   // replace the '\n' with the terminator
        printf("Welcome, %s!\n", heroName);
    }
    return 0;
}
```

__Pointers:__ Every variable lives somewhere in memory, and that location has a numeric __address__. A __pointer__ is a variable that stores an address. Two operators are all you need: `&` ("address of") gets the address of a variable, and `*` ("dereference") accesses the value stored at an address:

```c
#include <stdio.h>

int main(void) {
    int health = 100;
    int *ptr = &health;          // ptr is a "pointer to int", holding the address of health

    printf("health = %d\n", health);
    printf("&health = %p\n", (void *)&health);   // the address (in hexadecimal)
    printf("ptr     = %p\n", (void *)ptr);       // the same address
    printf("*ptr    = %d\n", *ptr);              // the value at that address: 100

    *ptr = 50;                   // writes through the pointer...
    printf("health = %d\n", health);             // ...so health is now 50
    return 0;
}
```

```mermaid
---
config:
  flowchart:
    wrappingWidth: 1000
---
flowchart LR
    P["ptr<br/>address: 0x7ffc10<br/>value: 0x7ffc1c"] -- "points to" --> H["health<br/>address: 0x7ffc1c<br/>value: 100"]
```

(The addresses above are just examples: they change every time the program runs.)

__Why pointers matter - functions that modify their arguments:__ Remember that functions receive copies of their arguments? If you pass the __address__ of a variable instead, the function can reach the original. That's why `scanf` needs `&age`. Here's the classic example:

```c
#include <stdio.h>

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void heal(int *health, int amount) {
    *health += amount;
    if (*health > 100) {
        *health = 100;
    }
}

int main(void) {
    int x = 1, y = 2;
    swap(&x, &y);
    printf("x=%d y=%d\n", x, y);        // x=2 y=1

    int health = 80;
    heal(&health, 50);
    printf("health=%d\n", health);      // 100
    return 0;
}
```

__Pointers and arrays:__ An array's name, when used in an expression, turns ("decays") into a pointer to its first element. And pointer arithmetic is scaled by the type: adding 1 to an `int *` moves forward by `sizeof(int)` bytes, to the next `int`. That's why `arr[i]` is exactly the same as `*(arr + i)`:

```c
#include <stdio.h>

int main(void) {
    int values[] = {10, 20, 30, 40};
    int *p = values;                       // same as &values[0]

    printf("%d %d\n", values[2], *(p + 2));   // 30 30

    // Walking through an array with a pointer
    for (int *it = values; it < values + 4; it++) {
        printf("%d ", *it);
    }
    printf("\n");
    return 0;
}
```

__The NULL pointer:__ `NULL` is a special value meaning "this pointer points to nothing". Dereferencing a `NULL` pointer crashes the program, so check pointers that might be `NULL` before using them: `if (ptr != NULL) { ... }`.

__const and pointers:__ The position of `const` changes the meaning. Read the declaration from right to left:

```c
#include <stdio.h>

int main(void) {
    int a = 1, b = 2;

    const int *p1 = &a;   // pointer to a const int: can't change the value through p1
    // *p1 = 5;           // error
    p1 = &b;              // OK: p1 can point somewhere else

    int *const p2 = &a;   // const pointer to an int: can't point somewhere else
    *p2 = 5;              // OK: the value can change
    // p2 = &b;           // error

    printf("a=%d *p1=%d\n", a, *p1);
    return 0;
}
```

Use `const` in function parameters whenever the function only reads the data (like `const int values[]` above, or `const char *name`). It documents your intent and lets the compiler catch mistakes.

__Common pointer mistakes:__

| Mistake | What happens | How to avoid it |
|---|---|---|
| Using an uninitialized pointer (`int *p; *p = 5;`) | Writes to a random address | Always initialize pointers (to `NULL` if nothing else) |
| Dereferencing `NULL` | Crash | Check before using pointers that may be `NULL` |
| Returning the address of a local variable | The variable no longer exists after the function returns | Return values, or use the heap (Chapter 8) |
| Going past the end of an array | Corrupts other data | Always track and check the size |

> __Unreal Engine connection:__ Pointers are everywhere in Unreal: actors and components are always handled through pointers (`AActor*`, `UStaticMeshComponent*`), and checking them before use (`if (Enemy != nullptr)` or `if (IsValid(Enemy))`) is a habit you'll use daily.

---

### 8. Memory management: stack, heap, malloc and free (C)

When your program runs, the operating system gives it a region of memory organized in areas, each with a different purpose:

```mermaid
---
config:
  flowchart:
    wrappingWidth: 1000
---
flowchart TB
    subgraph M["Memory of a running program"]
        direction TB
        S["Stack<br/>local variables and function calls<br/>grows and shrinks automatically"]
        F["(free space)"]
        H["Heap<br/>memory you request with malloc<br/>and give back with free"]
        D["Data<br/>global and static variables"]
        C["Code (text)<br/>the machine instructions of your program"]
        S --- F --- H --- D --- C
    end
```

__The stack:__ Every time a function is called, a block of memory (a stack frame) is pushed with its parameters and local variables, and it is automatically released when the function returns. It's very fast, but small (often 1 MB on Windows and 8 MB on Linux), and its data only lives while the function is running.

__The heap:__ A large pool of memory where you can request blocks of any size, at any moment, and they stay alive until __you__ release them. You need the heap when the amount of data is only known while the program runs (how many enemies are in this level?), when data is too big for the stack, or when data must outlive the function that created it.

| | Stack | Heap |
|---|---|---|
| Allocation | Automatic (declaring a local variable) | Manual (`malloc`, `calloc`, `realloc`) |
| Release | Automatic, when the function returns | Manual, with `free` |
| Speed | Very fast | Slower |
| Size | Small and fixed | Large (limited by your system's memory) |
| Lifetime | Until the end of the block | Until you call `free` |

__malloc and free:__ `malloc(bytes)` (from `<stdlib.h>`) reserves a block on the heap and returns a pointer to it, or `NULL` if there is no memory available. `free(pointer)` gives that block back. Every `malloc` must have exactly one matching `free`:

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    size_t count = 5;    // imagine this number came from a file or from the user

    // sizeof *scores = the size of one element, so this is "room for 5 ints"
    int *scores = malloc(count * sizeof *scores);
    if (scores == NULL) {
        fprintf(stderr, "Out of memory!\n");   // stderr: the error output
        return 1;
    }

    for (size_t i = 0; i < count; i++) {
        scores[i] = (int)(i + 1) * 10;         // use it just like an array
    }
    for (size_t i = 0; i < count; i++) {
        printf("%d ", scores[i]);
    }
    printf("\n");

    free(scores);        // give the memory back
    scores = NULL;       // good habit: a NULL pointer is easier to detect than a dangling one
    return 0;
}
```

The other allocation functions are `calloc(count, size)`, which works like `malloc` but fills the memory with zeros, and `realloc(pointer, newSize)`, which resizes a block (possibly moving it to a new address, while keeping the content).

__A growable array:__ With `realloc` we can build an array that grows as needed. This is, in essence, how C++'s `std::vector` (Chapter 17) and Unreal's `TArray` work internally: when the array is full, it allocates a bigger block (usually double the size), and moves the elements there:

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
    size_t size;       // how many elements are in use
    size_t capacity;   // how many fit in the allocated block
} IntList;

int intlist_push(IntList *list, int value) {
    if (list->size == list->capacity) {
        size_t newCapacity = list->capacity == 0 ? 4 : list->capacity * 2;
        // realloc into a temporary pointer: if it fails, the old block is still valid
        int *newData = realloc(list->data, newCapacity * sizeof *newData);
        if (newData == NULL) {
            return 0;                         // failure
        }
        list->data = newData;
        list->capacity = newCapacity;
    }
    list->data[list->size++] = value;
    return 1;                                 // success
}

void intlist_free(IntList *list) {
    free(list->data);
    list->data = NULL;
    list->size = list->capacity = 0;
}

int main(void) {
    IntList list = {NULL, 0, 0};
    for (int i = 1; i <= 10; i++) {
        if (!intlist_push(&list, i * i)) {
            intlist_free(&list);
            return 1;
        }
        printf("size=%zu capacity=%zu\n", list.size, list.capacity);
    }
    intlist_free(&list);
    return 0;
}
```

(The `->` operator accesses a member through a pointer to a struct. Structs are the topic of the next chapter.)

__The classic memory bugs:__ Manual memory management is powerful but unforgiving. These are the bugs every C programmer meets sooner or later:

| Bug | What it is | Typical symptom |
|---|---|---|
| __Memory leak__ | Forgetting to `free` memory you no longer need | Memory use grows until the program (or system) slows down |
| __Use after free__ (dangling pointer) | Using a pointer after its memory was freed | Random crashes or corrupted data, often far from the real bug |
| __Double free__ | Calling `free` twice on the same block | Crash, or heap corruption |
| __Buffer overflow__ | Writing past the end of a block | Corrupted variables, crashes, security holes |
| __Uninitialized read__ | Reading memory before writing to it | Values that change between runs |

__Let the tools find them:__ Compile with __AddressSanitizer__ while developing. It adds checks around every memory access and stops the program with a detailed report (the exact line of the bad access and where the memory was allocated or freed):

```bash
gcc -g -fsanitize=address,undefined main.c -o main    # Linux and macOS (GCC or Clang)
cl /Zi /fsanitize=address main.c                      # Windows (MSVC)
```

On Linux, __Valgrind__ (`valgrind --leak-check=full ./main`) is another classic tool to find leaks and invalid accesses without recompiling.

__The ownership rule:__ For every block of heap memory, there must be a clear __owner__: the piece of code responsible for freeing it. A good pattern in C is to pair functions, like `intlist_push` / `intlist_free` above, or `create` / `destroy`, and document who owns what. C++ takes this idea and makes it automatic, with destructors and smart pointers (Chapters 14 and 18).

> __Unreal Engine connection:__ In Unreal you'll rarely call `malloc` or `free` directly. Objects derived from `UObject` are managed by a __garbage collector__, and other memory is handled by containers (`TArray`) and smart pointers (`TUniquePtr`, `TSharedPtr`). But understanding the stack, the heap and ownership is what lets you understand why Unreal has these rules, and how to debug a crash when one of them is broken.

---

### 9. Structs, enums and unions (C)

__Structs:__ A `struct` groups related variables (called __members__ or fields) into a single new type. Instead of juggling `playerName`, `playerHealth`, `playerX` and `playerY`, you have one `Player`:

```c
#include <stdio.h>

struct Player {
    char name[32];
    int health;
    float x, y;
};

int main(void) {
    struct Player hero = {"Ada", 100, 0.0f, 0.0f};          // values in member order
    struct Player rival = {.name = "Grim", .health = 80};   // designated initializers (C99):
                                                            // members not listed become 0
    hero.health -= 15;          // the dot operator accesses a member
    hero.x = 3.5f;

    printf("%s: %d HP at (%.1f, %.1f)\n", hero.name, hero.health, hero.x, hero.y);
    printf("%s: %d HP at (%.1f, %.1f)\n", rival.name, rival.health, rival.x, rival.y);
    return 0;
}
```

__typedef:__ Writing `struct Player` everywhere gets repetitive. `typedef` creates an alias for a type, so you can write just `Player`. Structs can also contain other structs:

```c
#include <stdio.h>

typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    char name[32];
    int health;
    Vec2 position;        // a struct inside a struct
} Player;

// Pass a pointer to modify the original, and use -> to access members through it
void movePlayer(Player *player, Vec2 delta) {
    player->position.x += delta.x;   // player->position is the same as (*player).position
    player->position.y += delta.y;
}

// Pass a const pointer to read without copying the whole struct
void printPlayer(const Player *player) {
    printf("%s (%d HP) at (%.1f, %.1f)\n", player->name, player->health,
           player->position.x, player->position.y);
}

int main(void) {
    Player party[3] = {                       // an array of structs
        {"Ada", 100, {0.0f, 0.0f}},
        {"Linus", 90, {2.0f, 1.0f}},
        {"Grace", 120, {5.0f, 5.0f}},
    };

    Vec2 step = {1.0f, 0.5f};
    for (int i = 0; i < 3; i++) {
        movePlayer(&party[i], step);
        printPlayer(&party[i]);
    }

    Player clone = party[0];                  // assignment copies every member
    clone.health = 1;
    printf("Original: %d, clone: %d\n", party[0].health, clone.health);  // 100, 1
    return 0;
}
```

Passing a struct by value copies all of it. For small structs (like `Vec2`) that's fine and even fast, but for bigger ones, pass a pointer (`const` if the function only reads it).

__Enums:__ An `enum` defines a set of named integer constants. They make code much more readable than "magic numbers" (`state = 2` means nothing; `state = STATE_PAUSED` is clear):

```c
#include <stdio.h>

typedef enum {
    STATE_MENU,         // 0
    STATE_PLAYING,      // 1
    STATE_PAUSED,       // 2
    STATE_GAME_OVER     // 3
} GameState;

const char *stateName(GameState state) {
    switch (state) {
        case STATE_MENU:      return "Menu";
        case STATE_PLAYING:   return "Playing";
        case STATE_PAUSED:    return "Paused";
        case STATE_GAME_OVER: return "Game Over";
    }
    return "Unknown";
}

int main(void) {
    GameState state = STATE_MENU;
    printf("State: %s\n", stateName(state));

    state = STATE_PLAYING;
    printf("State: %s (stored as %d)\n", stateName(state), state);
    return 0;
}
```

Ps. A nice bonus of using `switch` with enums: if you add a new value to the enum and forget to handle it in a `switch`, compiling with `-Wall` warns you about the missing case.

__Unions:__ A `union` looks like a struct, but all its members share the __same memory__: it can hold only one of them at a time, and its size is the size of its biggest member. Unions are used to save memory when a value can be "one of several things". Since the union itself doesn't remember which member is in use, they are almost always wrapped in a struct with an enum __tag__, a pattern called a __tagged union__:

```c
#include <stdio.h>

typedef enum { EVENT_KEY_PRESS, EVENT_MOUSE_CLICK, EVENT_QUIT } EventType;

typedef struct {
    EventType type;           // the "tag": says which union member is valid
    union {
        char key;             // valid when type == EVENT_KEY_PRESS
        struct {
            int x, y;
        } click;              // valid when type == EVENT_MOUSE_CLICK
    } data;
} Event;

void handleEvent(const Event *event) {
    switch (event->type) {
        case EVENT_KEY_PRESS:
            printf("Key pressed: %c\n", event->data.key);
            break;
        case EVENT_MOUSE_CLICK:
            printf("Click at (%d, %d)\n", event->data.click.x, event->data.click.y);
            break;
        case EVENT_QUIT:
            printf("Quit requested\n");
            break;
    }
}

int main(void) {
    Event events[] = {
        {.type = EVENT_KEY_PRESS, .data.key = 'w'},
        {.type = EVENT_MOUSE_CLICK, .data.click = {120, 45}},
        {.type = EVENT_QUIT},
    };
    for (int i = 0; i < 3; i++) {
        handleEvent(&events[i]);
    }
    printf("sizeof(Event) = %zu bytes\n", sizeof(Event));
    return 0;
}
```

C++17 offers a type-safe version of this idea, `std::variant`, which we'll see in Chapter 22.

__Padding and alignment:__ The size of a struct isn't always the sum of its members. Processors read memory faster when values are __aligned__ (an `int` at an address that is a multiple of 4, for example), so the compiler inserts invisible padding bytes between members. Ordering members from the biggest to the smallest usually reduces the waste:

```c
#include <stdio.h>

struct Wasteful { char a; int b; char c; };   // 1 + 3 (padding) + 4 + 1 + 3 (padding)
struct Compact  { int b; char a; char c; };   // 4 + 1 + 1 + 2 (padding)

int main(void) {
    printf("Wasteful: %zu bytes\n", sizeof(struct Wasteful));  // typically 12
    printf("Compact:  %zu bytes\n", sizeof(struct Compact));   // typically 8
    return 0;
}
```

> __Unreal Engine connection:__ In Unreal, plain data types are written as structs with an `F` prefix (`FVector`, `FRotator`, `FHitResult`) and enums with an `E` prefix (`ECollisionChannel`). You'll also create your own with the `USTRUCT()` and `UENUM()` macros, so they can be edited in the Unreal Editor and used in Blueprints.

---

### 10. Compilation, linking and header files (C)

So far we've treated `gcc main.c -o main` as one magic step. In reality, building a program happens in four stages, and knowing them is what lets you understand (and fix) build errors:

```mermaid
---
config:
  flowchart:
    wrappingWidth: 1000
---
flowchart LR
    A["main.c<br/>source code"] -->|"1. Preprocessor<br/>handles includes and macros"| B["main.i<br/>expanded source"]
    B -->|"2. Compiler<br/>checks and translates"| C["main.s<br/>assembly"]
    C -->|"3. Assembler"| D["main.o<br/>object file<br/>(machine code)"]
    D -->|"4. Linker<br/>combines object files<br/>and libraries"| E["main<br/>executable"]
    L["other .o files<br/>and libraries"] --> E
```

You can stop the process after each stage to look at the result:

```bash
gcc -E main.c -o main.i    # 1. preprocess only (try opening main.i: it's huge!)
gcc -S main.c -o main.s    # 2. compile to assembly
gcc -c main.c -o main.o    # 3. assemble into an object file
gcc main.o -o main         # 4. link into an executable
```

__The preprocessor:__ Before the real compilation, the preprocessor processes every line starting with `#`. It doesn't understand C: it just manipulates text.

* `#include <file.h>` pastes the content of a file in place (angle brackets search the system's folders, quotes `"file.h"` search your project's folder first).
* `#define NAME value` replaces every occurrence of `NAME` with `value`.
* `#ifdef`, `#ifndef`, `#if`, `#else` and `#endif` include or remove code depending on a condition, which is called __conditional compilation__.

```c
#include <stdio.h>

#define SQUARE_BAD(x) x * x          // a function-like macro... with a bug
#define SQUARE(x) ((x) * (x))        // always wrap macro parameters in parentheses

int main(void) {
    printf("SQUARE_BAD(2 + 3) = %d\n", SQUARE_BAD(2 + 3));  // 2 + 3 * 2 + 3 = 11 (!)
    printf("SQUARE(2 + 3)     = %d\n", SQUARE(2 + 3));      // ((2 + 3) * (2 + 3)) = 25

    // Conditional compilation: only one of these lines ends up in the program
#if defined(_WIN32)
    printf("Built for Windows\n");
#elif defined(__APPLE__)
    printf("Built for macOS\n");
#elif defined(__linux__)
    printf("Built for Linux\n");
#else
    printf("Built for another system\n");
#endif

#ifdef DEBUG
    printf("Debug build: extra checks enabled\n");   // compile with -DDEBUG to enable
#endif

    printf("This is line %d of %s\n", __LINE__, __FILE__);   // built-in macros
    return 0;
}
```

Macros are powerful, but since they are blind text replacement, they ignore types and scopes and produce confusing errors. In modern code (especially C++), prefer `const` variables, enums and functions, and keep macros for what only they can do, like conditional compilation.

__Splitting a program into several files:__ Real programs have many source files. The convention is:

* A __header file__ (`.h`) contains __declarations__: types, function prototypes and constants. It's the "public menu" of a module.
* A __source file__ (`.c`) contains the __definitions__: the actual function bodies.

Let's create a small 2D vector module. First, the header __vec2.h__:

```c
#ifndef VEC2_H      // include guard: if VEC2_H isn't defined yet...
#define VEC2_H      // ...define it now, so a second #include of this file is skipped

typedef struct {
    float x;
    float y;
} Vec2;

Vec2 vec2_add(Vec2 a, Vec2 b);
Vec2 vec2_scale(Vec2 v, float factor);
float vec2_length(Vec2 v);

#endif // VEC2_H
```

Then the implementation, __vec2.c__:

```c
#include "vec2.h"
#include <math.h>

Vec2 vec2_add(Vec2 a, Vec2 b) {
    Vec2 result = {a.x + b.x, a.y + b.y};
    return result;
}

Vec2 vec2_scale(Vec2 v, float factor) {
    Vec2 result = {v.x * factor, v.y * factor};
    return result;
}

float vec2_length(Vec2 v) {
    return sqrtf(v.x * v.x + v.y * v.y);
}
```

And finally __main.c__, which only needs to include the header to use the module:

```c
#include <stdio.h>
#include "vec2.h"

int main(void) {
    Vec2 position = {1.0f, 2.0f};
    Vec2 velocity = {3.0f, 4.0f};

    position = vec2_add(position, vec2_scale(velocity, 2.0f));
    printf("position = (%.1f, %.1f)\n", position.x, position.y);   // (7.0, 10.0)
    printf("speed = %.1f\n", vec2_length(velocity));                // 5.0
    return 0;
}
```

To build, give the compiler all the source files (never the headers: they are pulled in by `#include`):

```bash
gcc main.c vec2.c -o game -lm
```

Or compile each file separately into an object file, then link them. This is what build systems do, so that when you change one file, only that file is recompiled:

```bash
gcc -c vec2.c -o vec2.o        # compile only (no linking)
gcc -c main.c -o main.o
gcc main.o vec2.o -o game -lm  # link
```

```mermaid
---
config:
  flowchart:
    wrappingWidth: 1000
---
flowchart LR
    H["vec2.h<br/>(declarations)"] -. "#35;include" .-> M["main.c"]
    H -. "#35;include" .-> V["vec2.c"]
    M -->|compile| MO["main.o<br/>calls vec2_add,<br/>but doesn't have its code"]
    V -->|compile| VO["vec2.o<br/>contains the code<br/>of vec2_add"]
    MO --> LK["Linker<br/>connects each call<br/>to its definition"]
    VO --> LK
    LK --> EXE["game<br/>(executable)"]
```

Each `.c` file is compiled __independently__ (it's called a __translation unit__). When the compiler sees `vec2_add` in `main.c`, the prototype in the header is enough: it trusts that the function exists somewhere. It's the linker's job to find the definition in one of the object files. This explains the two families of errors you'll see:

| Error | Stage | Usual cause |
|---|---|---|
| `implicit declaration of function 'vec2_add'` | Compiler | Forgot to `#include` the header that declares it |
| `vec2.h: No such file or directory` | Preprocessor | Wrong file name or folder (use `-I folder` to add include folders) |
| `undefined reference to 'vec2_add'` (GCC) / `unresolved external symbol` (MSVC) | Linker | The definition wasn't linked: forgot `vec2.c` in the command, or a library like `-lm` |
| `multiple definition of 'something'` | Linker | A function or variable was __defined__ in a header included by several `.c` files |

__Sharing (or hiding) global names:__ The rule is: declare in headers, define in exactly one source file. For global variables, `extern` declares without defining. And `static` at file level does the opposite: it makes a function or variable __private__ to its `.c` file, invisible to the linker:

```c
// settings.h
extern int g_volume;              // declaration: "this variable exists somewhere"

// settings.c
int g_volume = 80;                // definition: in exactly one .c file
static int s_loadCount = 0;       // private to settings.c
static void logLoad(void) {       // private to settings.c
    s_loadCount++;
}
```

__Libraries:__ A library is a package of already-compiled code. A __static library__ (`.a` on Linux and macOS, `.lib` on Windows) is copied into your executable when linking. A __dynamic (shared) library__ (`.so` on Linux, `.dylib` on macOS, `.dll` on Windows) stays a separate file, loaded when the program starts. With GCC and Clang, `-I` adds a folder to search for headers, `-L` adds a folder to search for libraries, and `-lname` links the library `name` (that's why the math library is `-lm`).

__Build systems:__ Typing compile commands for dozens of files doesn't scale. __Make__ is the classic tool: a __Makefile__ lists what each file depends on, and Make rebuilds only what changed (the indented lines must start with a Tab character, not spaces):

```make
CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -g

game: main.o vec2.o
	$(CC) main.o vec2.o -o game -lm

main.o: main.c vec2.h
	$(CC) $(CFLAGS) -c main.c

vec2.o: vec2.c vec2.h
	$(CC) $(CFLAGS) -c vec2.c

clean:
	rm -f *.o game
```

__CMake__ is the most popular build system for C and C++ today. Rather than building directly, it __generates__ the build files for your platform (Makefiles, Ninja files or a Visual Studio solution), so the same project builds everywhere. A minimal __CMakeLists.txt__ for our example:

```cmake
cmake_minimum_required(VERSION 3.20)
project(VecDemo LANGUAGES C)

set(CMAKE_C_STANDARD 17)

add_executable(game main.c vec2.c)

if(NOT MSVC)
    target_link_libraries(game PRIVATE m)   # the math library (not needed with MSVC)
endif()
```

```bash
cmake -S . -B build        # configure: generate the build files in the "build" folder
cmake --build build        # build
```

The game in the final chapter comes with a CMakeLists.txt like this one.

> __Unreal Engine connection:__ Unreal uses its own build system, the __Unreal Build Tool__, where each module has a `.Build.cs` file (written in C#) listing its dependencies, much like `target_link_libraries` in CMake. Unreal also runs a code generator, the __Unreal Header Tool__, before compiling: that's where the `#include "MyActor.generated.h"` line at the top of every Unreal class comes from. And you'll see macros everywhere (`UCLASS()`, `UPROPERTY()`, `GENERATED_BODY()`), so understanding the preprocessor really pays off.

---

### 11. Procedural programming and function pointers (C)

__Procedural programming__ is the paradigm C is built for: a program is organized as __data__ (variables and structs) plus __procedures__ (functions) that operate on that data. You solve a big problem by breaking it into smaller functions, top-down, until each function does one clear thing.

__Modules: data + the functions that operate on it:__ A common C pattern is to group a struct with a set of functions named after it, and treat them as a unit. Only those functions touch the struct's members directly, so the rules (like "health stays between 0 and the maximum") are enforced in a single place:

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char name[32];
    int health;
    int maxHealth;
} Character;

Character *character_create(const char *name, int maxHealth) {
    Character *c = malloc(sizeof *c);
    if (c != NULL) {
        snprintf(c->name, sizeof(c->name), "%s", name);
        c->health = maxHealth;
        c->maxHealth = maxHealth;
    }
    return c;
}

void character_take_damage(Character *c, int amount) {
    c->health -= amount;
    if (c->health < 0) {
        c->health = 0;              // the rule lives here, and only here
    }
}

void character_heal(Character *c, int amount) {
    c->health += amount;
    if (c->health > c->maxHealth) {
        c->health = c->maxHealth;
    }
}

void character_print(const Character *c) {
    printf("%s: %d/%d HP\n", c->name, c->health, c->maxHealth);
}

void character_destroy(Character *c) {
    free(c);
}

int main(void) {
    Character *hero = character_create("Ada", 100);
    if (hero == NULL) {
        return 1;
    }
    character_take_damage(hero, 130);
    character_print(hero);     // Ada: 0/100 HP
    character_heal(hero, 40);
    character_print(hero);     // Ada: 40/100 HP
    character_destroy(hero);
    return 0;
}
```

Look closely, because this is object-oriented thinking without objects. In C++ (Chapters 13 and 14), the struct and its functions merge into a __class__, `character_create` and `character_destroy` become a __constructor__ and a __destructor__ that run automatically, and the compiler can enforce that nobody else touches `health` directly.

__Function pointers:__ Functions also live in memory, so you can have a pointer to a function, store it in a variable, pass it to other functions and call it later. The syntax looks strange at first: `int (*operation)(int, int)` reads as "operation is a pointer to a function that takes two ints and returns an int". A `typedef` makes it much more readable:

```c
#include <stdio.h>

int add(int a, int b) { return a + b; }
int subtract(int a, int b) { return a - b; }
int multiply(int a, int b) { return a * b; }

typedef int (*BinaryOp)(int, int);    // BinaryOp = "pointer to a function (int, int) -> int"

int main(void) {
    int (*operation)(int, int) = add; // without typedef
    printf("add: %d\n", operation(6, 3));

    BinaryOp ops[] = {add, subtract, multiply};      // an array of functions!
    const char *names[] = {"add", "subtract", "multiply"};
    for (int i = 0; i < 3; i++) {
        printf("%s(6, 3) = %d\n", names[i], ops[i](6, 3));
    }
    return 0;
}
```

__Callbacks:__ A __callback__ is a function you pass to another function, so it can "call you back" at the right moment. The standard library's `qsort` is the classic example: it knows how to sort anything, but it asks __you__ how to compare two elements:

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    const char *name;
    int score;
} Entry;

// qsort gives us pointers to two elements as const void * (pointers to "anything")
int byScoreDescending(const void *a, const void *b) {
    const Entry *ea = a;
    const Entry *eb = b;
    return (eb->score > ea->score) - (eb->score < ea->score);  // negative, 0 or positive
}

int main(void) {
    Entry leaderboard[] = {{"Ada", 320}, {"Linus", 990}, {"Grace", 540}, {"Alan", 75}};
    size_t count = sizeof(leaderboard) / sizeof(leaderboard[0]);

    qsort(leaderboard, count, sizeof(Entry), byScoreDescending);

    for (size_t i = 0; i < count; i++) {
        printf("%zu. %-6s %d\n", i + 1, leaderboard[i].name, leaderboard[i].score);
    }
    return 0;
}
```

Note the `void *` parameters: it's how C writes "generic" code, at the cost of type safety (nothing stops you from passing the wrong type). C++ templates (Chapter 16) solve this problem.

__A state machine with a table of function pointers:__ Games are full of __state machines__: the game itself (menu, playing, game over), enemy AI (patrol, chase, attack), animations. With an enum for the states and an array of function pointers indexed by it, the main loop becomes a one-liner that doesn't need to know any state in particular:

```mermaid
stateDiagram-v2
    [*] --> Menu
    Menu --> Playing : start
    Playing --> GameOver : after 3 turns
    GameOver --> [*]
```

```c
#include <stdio.h>

typedef enum { STATE_MENU, STATE_PLAYING, STATE_GAME_OVER, STATE_QUIT } GameState;

typedef struct {
    int turn;
} Game;

// Every state has an "update" function that returns the next state
typedef GameState (*StateUpdate)(Game *game);

GameState updateMenu(Game *game) {
    printf("[Menu] Starting a new game...\n");
    game->turn = 0;
    return STATE_PLAYING;
}

GameState updatePlaying(Game *game) {
    game->turn++;
    printf("[Playing] Turn %d\n", game->turn);
    return game->turn >= 3 ? STATE_GAME_OVER : STATE_PLAYING;
}

GameState updateGameOver(Game *game) {
    printf("[Game Over] You survived %d turns\n", game->turn);
    return STATE_QUIT;
}

int main(void) {
    const StateUpdate updates[] = {     // designated array initializers (C99)
        [STATE_MENU] = updateMenu,
        [STATE_PLAYING] = updatePlaying,
        [STATE_GAME_OVER] = updateGameOver,
    };

    Game game = {0};
    GameState state = STATE_MENU;
    while (state != STATE_QUIT) {
        state = updates[state](&game);  // call the function of the current state
    }
    return 0;
}
```

Keep this example in mind: choosing which function to call __at runtime__, through a table of function pointers, is exactly how C++ __virtual functions__ work under the hood (Chapter 15).

> __Unreal Engine connection:__ Callbacks are everywhere in Unreal, in a type-safe form called __delegates__: "call this function when the player overlaps this box", "call this when the button is clicked", "call this when the timer ends". State machines are just as common, from AI behavior to the Animation Blueprint's state machines.

---

### 12. From C to C++: references, namespaces and function overloading (C++)

Welcome to C++! Everything you learned about C still applies (variables, loops, functions, pointers, structs, the compilation model), but from now on our files end with `.cpp`, we compile them with `g++` (or `clang++`, or `cl /EHsc`) and we start using the tools C++ adds on top of C.

__Input, output and strings, the C++ way:__ Instead of `printf` and `scanf`, C++ uses __streams__: `std::cout` for output, `std::cin` for input and `std::cerr` for errors. And instead of `char` arrays, `std::string` gives you text that grows as needed, can be compared with `==` and joined with `+`, and manages its own memory:

```cpp
#include <iostream>
#include <string>

int main() {
    std::string name;
    std::cout << "What's your name? ";
    std::getline(std::cin, name);        // reads a whole line, spaces included

    std::string greeting = "Hello, " + name + "!";   // + joins strings
    std::cout << greeting << '\n';
    std::cout << "Your name has " << name.size() << " characters\n";

    if (name == "Ada") {                 // == compares the text itself
        std::cout << "Welcome back!\n";
    }

    int level = 0;
    std::cout << "Starting level? ";
    std::cin >> level;                   // >> reads a value (no & needed)
    std::cout << "Starting at level " << level << '\n';
    // main is special: if it ends without a return, it returns 0
}
```

Ps. You'll see `std::endl` in many tutorials. It prints a new line and also __flushes__ the output (forces it to be written immediately), which is slower. Using `'\n'` is usually all you need.

__Small changes with a big impact:__ C++ also fixes many of C's rough edges:

```cpp
#include <iostream>

enum class Color { Red, Green, Blue };           // scoped enum: use Color::Red
enum class Light { Red, Yellow, Green };         // no name clash with Color::Red!

struct Vec2 {                                    // no typedef needed:
    float x;                                     // Vec2 is already a type name
    float y;
};

constexpr int kMaxLevel = 99;                    // a constant computed at compile time

int main() {
    auto lives = 3;                // auto: the compiler deduces the type (int)
    auto speed = 4.5;              // double
    bool alive = true;             // bool is built in, no header needed
    int* target = nullptr;         // nullptr: a type-safe "points to nothing" (instead of NULL)

    int level{7};                  // brace initialization...
    // int broken{3.7};            // ...refuses "narrowing": error, 3.7 doesn't fit in an int
    int rounded = static_cast<int>(3.7);   // C++ style explicit cast (easier to search for)

    Vec2 position{1.0f, 2.0f};
    Color color = Color::Green;
    // int n = color;              // error: scoped enums don't silently turn into ints
    int colorIndex = static_cast<int>(color);

    std::cout << std::boolalpha;   // print bools as true/false instead of 1/0
    std::cout << lives << ' ' << speed << ' ' << alive << ' ' << (target == nullptr) << '\n';
    std::cout << level << ' ' << rounded << ' ' << colorIndex << ' ' << kMaxLevel << '\n';
    std::cout << '(' << position.x << ", " << position.y << ")\n";
}
```

Prefer `enum class` over plain `enum`, `nullptr` over `NULL` or `0`, `static_cast` over C-style casts, and `constexpr` (or `const`) over `#define` for constants.

__Namespaces:__ In big programs (and when using libraries), names collide: two libraries may both have a function called `play` or `init`. C programmers avoid this with prefixes (`vec2_add`, `audio_play`). C++ has __namespaces__, named scopes that group related names. That's what the `std::` prefix is: everything in the standard library lives in the `std` namespace.

```cpp
#include <iostream>

namespace audio {
    void play(const char* sound) {
        std::cout << "[audio] playing " << sound << '\n';
    }
}

namespace network {
    void play(const char* match) {
        std::cout << "[network] joining " << match << '\n';
    }
}

namespace game::physics {            // nested namespace (C++17)
    constexpr double kGravity = 9.81;
}

int main() {
    audio::play("jump.wav");         // :: is the scope resolution operator
    network::play("match 42");
    std::cout << "gravity: " << game::physics::kGravity << '\n';

    namespace phys = game::physics;  // a namespace alias (a shorter name)
    using std::cout;                 // bring a single name into this scope
    cout << "still gravity: " << phys::kGravity << '\n';
}
```

Ps. You'll often see `using namespace std;` at the top of examples, so they can write `cout` and `string` without `std::`. It's fine in small programs, but __never put it in a header file__: it would dump hundreds of names into every file that includes that header, bringing back the very collisions namespaces were created to prevent.

__References:__ A __reference__ is an alias, another name for an existing variable. It's declared with `&` after the type. Once created, everything you do to the reference happens to the original variable:

```cpp
#include <iostream>
#include <string>

void heal(int& health, int amount) {        // health is a reference to the caller's variable
    health += amount;
}

void printName(const std::string& name) {   // const reference: no copy, and read-only
    std::cout << "Name: " << name << '\n';
}

int main() {
    int hp = 50;
    int& alias = hp;        // alias IS hp, under another name
    alias = 70;
    std::cout << hp << '\n';    // 70

    heal(hp, 20);           // no & at the call site: it looks like a normal call
    std::cout << hp << '\n';    // 90

    std::string title = "Sir Reginald the Unbreakable, Keeper of the Northern Gate";
    printName(title);       // passes the original string, without copying it
}
```

References solve the same problem as pointers in Chapter 7 (letting a function modify the caller's variable), with a cleaner syntax and fewer ways to go wrong. The `const` reference is one of the most common things you'll write in C++: it lets a function read a large object (a string, a vector, a big struct) __without the cost of a copy__ and without the risk of modifying it.

| | Pointer (`int* p`) | Reference (`int& r`) |
|---|---|---|
| Can be null | Yes (`nullptr`) | No, it must refer to something |
| Must be initialized | No (but it should be) | Yes |
| Can change what it points to | Yes | No, it's bound for life |
| Syntax to access the value | `*p` | Just `r` |
| Typical use | Optional things, heap objects, arrays | Function parameters, aliases |

__Never return a reference (or pointer) to a local variable:__ the local variable is destroyed when the function returns, leaving a __dangling reference__. Compilers usually warn about it, so pay attention to warnings.

__Function overloading:__ In C, every function needs a unique name (`abs`, `labs`, `fabs`...). In C++, several functions can share the same name as long as their __parameters are different__. The compiler picks the right one by looking at the arguments:

```cpp
#include <iostream>
#include <string>

void describe(int value)                { std::cout << "int: " << value << '\n'; }
void describe(double value)             { std::cout << "double: " << value << '\n'; }
void describe(const std::string& value) { std::cout << "string: " << value << '\n'; }
void describe(int x, int y)             { std::cout << "point: (" << x << ", " << y << ")\n"; }

// Default arguments: parameters with a default value can be omitted (they must come last)
void spawnEnemy(const std::string& type, int level = 1, bool isBoss = false) {
    std::cout << "Spawned " << type << " (level " << level << ")"
              << (isBoss ? " [BOSS]" : "") << '\n';
}

int main() {
    describe(42);
    describe(3.14);
    describe(std::string("hello"));
    describe(3, 4);

    spawnEnemy("goblin");          // level 1, not a boss
    spawnEnemy("orc", 5);          // level 5, not a boss
    spawnEnemy("dragon", 20, true);
}
```

You can't overload functions that differ only in their return type, since the compiler can't know which one you want from the call alone.

Ps. To support overloading, C++ compilers encode the parameter types into the names they give the linker (it's called __name mangling__), so `describe(int)` and `describe(double)` become different symbols. That's why, to call C++ code from C (or vice versa), you'll see declarations wrapped in `extern "C" { ... }`, which turns mangling off.

> __Unreal Engine connection:__ Unreal code passes objects by const reference all the time (`void SetTarget(const FVector& Location)`), and uses `nullptr` and `static_cast` like modern C++. Unreal's own strings are `FString` (general text), `FName` (fast, case-insensitive identifiers) and `FText` (text shown to players, which can be translated). And Unreal uses prefixes on type names instead of namespaces, as you'll see in the BONUS section.

---

### 13. Object-oriented programming: classes and objects (C++)

In Chapter 11 we grouped a struct with the functions that operate on it (`character_create`, `character_take_damage`...) and promised ourselves that nobody else would touch its members. __Object-oriented programming (OOP)__ turns that promise into a language feature. A __class__ is a blueprint that bundles data (__member variables__) and behavior (__member functions__, also called __methods__). An __object__ is an instance built from that blueprint:

```cpp
#include <iostream>
#include <string>

class Player {
public:                                   // accessible from anywhere
    void setName(const std::string& newName) {
        name = newName;
    }

    void takeDamage(int amount) {
        health -= amount;
        if (health < 0) {
            health = 0;                   // the rule is enforced here, always
        }
    }

    bool isAlive() const {                // const: this method doesn't modify the object
        return health > 0;
    }

    void print() const {
        std::cout << name << ": " << health << "/" << kMaxHealth << " HP\n";
    }

private:                                  // accessible only by the class's own methods
    static constexpr int kMaxHealth = 100;  // static: one value shared by all Players
    std::string name = "Unnamed";
    int health = kMaxHealth;
};

int main() {
    Player hero;                  // an object (an instance of Player)
    Player sidekick;              // another, completely independent object

    hero.setName("Ada");
    sidekick.setName("Linus");
    hero.takeDamage(30);
    sidekick.takeDamage(250);

    hero.print();                 // Ada: 70/100 HP
    sidekick.print();             // Linus: 0/100 HP
    std::cout << std::boolalpha << "Linus alive? " << sidekick.isAlive() << '\n';

    // hero.health = 9999;        // error: 'health' is private
}
```

__Access specifiers:__

| Specifier | Who can access the member |
|---|---|
| `public` | Anyone |
| `protected` | The class itself and classes derived from it (Chapter 15) |
| `private` | Only the class itself |

__class vs struct:__ In C++, they are almost identical: both can have member functions, constructors, inheritance and so on. The only difference is the default access: members of a `struct` are `public` by default, and members of a `class` are `private` by default. The common convention is to use `struct` for simple bundles of data with no rules to protect (like `Vec2`), and `class` when there are __invariants__ (rules like "health is never negative") that the methods must protect.

__const member functions:__ A method marked `const` (like `isAlive() const`) promises not to modify the object. Only `const` methods can be called on a `const` object or through a `const` reference, so mark every method that only reads data as `const`. It's a habit that prevents many bugs.

__The this pointer:__ Inside a method, `this` is a pointer to the object the method was called on. When you write `health` inside `takeDamage`, the compiler reads it as `this->health`. You'll use `this` explicitly when a parameter has the same name as a member, or when an object needs to pass itself to another function.

__Declaring in the header, defining in the source:__ For bigger classes, the class definition (with method declarations) goes in a header, and the method bodies go in a `.cpp` file, using the __scope resolution operator__ `ClassName::methodName`. Here both parts are in one file, so you can run it, but in a real project the split would be `Inventory.h` and `Inventory.cpp`:

```cpp
#include <iostream>
#include <string>

// ----- Inventory.h -----
class Inventory {
public:
    bool addItem(const std::string& item);
    void print() const;

private:
    static constexpr int kCapacity = 3;
    std::string items[kCapacity];
    int count = 0;
};

// ----- Inventory.cpp -----
bool Inventory::addItem(const std::string& item) {
    if (count == kCapacity) {
        std::cout << "Inventory full, can't carry the " << item << '\n';
        return false;
    }
    items[count++] = item;
    return true;
}

void Inventory::print() const {
    std::cout << "Inventory (" << count << "/" << kCapacity << "):";
    for (int i = 0; i < count; i++) {
        std::cout << ' ' << items[i];
    }
    std::cout << '\n';
}

// ----- main.cpp -----
int main() {
    Inventory bag;
    bag.addItem("sword");
    bag.addItem("shield");
    bag.addItem("potion");
    bag.addItem("lantern");
    bag.print();
}
```

```mermaid
classDiagram
    class Player {
        -string name
        -int health
        +setName(newName)
        +takeDamage(amount)
        +isAlive() bool
        +print()
    }
    class Inventory {
        -string items[3]
        -int count
        +addItem(item) bool
        +print()
    }
```

(In class diagrams, `-` marks private members and `+` marks public ones.)

__The four pillars of OOP:__ You'll often hear that object-oriented programming rests on four ideas. We've just seen the first two, and the next chapters cover the rest:

| Pillar | Meaning | Where |
|---|---|---|
| __Encapsulation__ | Keep data and the functions that operate on it together, and hide the internals | This chapter and the next |
| __Abstraction__ | Expose simple operations (`takeDamage`) and hide the complexity behind them | This chapter and the next |
| __Inheritance__ | Create new classes based on existing ones | Chapter 15 |
| __Polymorphism__ | Treat different types through a common interface, each behaving in its own way | Chapter 15 |

> __Unreal Engine connection:__ Unreal is deeply object-oriented: every actor you place in a level is an object of some class (`AActor`, `ACharacter`, your own `AMyEnemy`...). Fun fact: Unreal's visual scripting system is called __Blueprints__ because a Blueprint is, literally, a class definition from which objects are created.

---

### 14. Constructors, destructors and encapsulation (C++)

__Constructors:__ A __constructor__ is a special method that runs automatically when an object is created, and its job is to put the object in a valid initial state. It has the same name as the class and no return type. A class can have several constructors (they are overloaded functions):

```cpp
#include <iostream>
#include <string>

class Enemy {
public:
    // Default constructor (no parameters): delegates to the other constructor
    Enemy() : Enemy("Slime", 10) {}

    // Member initializer list: initializes the members before the body runs
    Enemy(const std::string& name, int health) : name_(name), health_(health) {
        std::cout << "  + " << name_ << " created (" << health_ << " HP)\n";
    }

    // Destructor: runs automatically when the object is destroyed
    ~Enemy() {
        std::cout << "  - " << name_ << " destroyed\n";
    }

private:
    std::string name_;   // the trailing _ is a common way to mark member variables
    int health_;
};

int main() {
    std::cout << "Start of main\n";
    Enemy goblin("Goblin", 30);
    {
        Enemy bat("Bat", 5);
        std::cout << "End of the inner block\n";
    }                                    // bat is destroyed here, automatically
    Enemy slime;                         // uses the default constructor
    std::cout << "End of main\n";
}                                        // slime, then goblin: reverse order of creation
```

Output:

```
Start of main
  + Goblin created (30 HP)
  + Bat created (5 HP)
End of the inner block
  - Bat destroyed
  + Slime created (10 HP)
End of main
  - Slime destroyed
  - Goblin destroyed
```

__The member initializer list__ (`: name_(name), health_(health)`) is the preferred way to initialize members: they are initialized directly, instead of being default-constructed first and then assigned in the body. Some members (references and `const` members) can only be initialized there. Members are always initialized in the order they are __declared in the class__, not in the order you list them, so keep both in the same order (`-Wall` warns you when they differ).

__Destructors:__ A __destructor__ (`~ClassName()`) runs automatically when the object's lifetime ends: when it goes out of scope (stack objects), or when it is deleted (heap objects, Chapter 18). A class has exactly one destructor, with no parameters. Its job is to release whatever the object acquired: memory, files, network connections. This automatic, predictable cleanup is the most important difference between C++ and C, and the foundation of RAII (Chapter 18).

__Default member initializers, = default and explicit:__

```cpp
#include <iostream>

class Weapon {
public:
    Weapon() = default;                      // "generate the default constructor for me"
    explicit Weapon(int damage) : damage_(damage) {}

    int damage() const { return damage_; }

private:
    int damage_ = 5;     // default member initializer: used when a constructor
                         // doesn't initialize this member
};

void showDamage(const Weapon& weapon) {
    std::cout << "Damage: " << weapon.damage() << '\n';
}

int main() {
    Weapon stick;                 // damage 5 (from the default member initializer)
    Weapon sword(25);
    showDamage(stick);
    showDamage(sword);
    // showDamage(40);            // error, thanks to explicit. Without it, C++ would
                                  // silently build a Weapon from 40 (an implicit conversion)
}
```

Mark constructors that take a single argument as `explicit`, unless you really want that implicit conversion. It prevents surprising bugs.

__Encapsulation and invariants:__ Encapsulation isn't about writing a getter and a setter for every member, which would be just as unprotected as a public member. It's about exposing __meaningful operations__ that keep the object's rules (its __invariants__) always true. Here, health is always between 0 and the maximum, no matter how the class is used:

```cpp
#include <algorithm>
#include <iostream>

class Health {
public:
    explicit Health(int maxHealth) : max_(std::max(1, maxHealth)), current_(max_) {
        ++aliveCount;
    }
    ~Health() { --aliveCount; }

    void damage(int amount) { current_ = std::max(0, current_ - std::max(0, amount)); }
    void heal(int amount)   { current_ = std::min(max_, current_ + std::max(0, amount)); }

    int current() const { return current_; }          // read-only access ("getters")
    float percent() const { return 100.0f * static_cast<float>(current_) / static_cast<float>(max_); }
    bool isDead() const { return current_ == 0; }

    inline static int aliveCount = 0;                 // static member: shared by all objects

private:
    int max_;
    int current_;
};

int main() {
    Health player(100);
    {
        Health boss(500);
        std::cout << "Objects alive: " << Health::aliveCount << '\n';   // 2
    }
    std::cout << "Objects alive: " << Health::aliveCount << '\n';       // 1

    player.damage(130);       // can't go below 0
    player.heal(-50);         // negative healing is ignored
    player.heal(40);
    std::cout << player.current() << " HP (" << player.percent() << "%)\n";   // 40 HP (40%)
}
```

```mermaid
---
config:
  flowchart:
    wrappingWidth: 1000
---
flowchart LR
    A["Memory is reserved<br/>(stack or heap)"] --> B["Constructor runs<br/>members initialized"]
    B --> C["Object is used<br/>methods keep the<br/>invariants true"]
    C --> D["End of scope<br/>or delete"]
    D --> E["Destructor runs<br/>resources released"]
    E --> F["Memory is freed"]
```

> __Unreal Engine connection:__ Unreal classes set their default values in the constructor (for example `PrimaryActorTick.bCanEverTick = true;`, or creating components with `CreateDefaultSubobject`), while gameplay setup goes in `BeginPlay()`, which runs when the game starts. For actors, cleanup goes in `EndPlay()` rather than the destructor, because Unreal's garbage collector decides when objects are actually destroyed.

---

### 15. Inheritance and polymorphism (C++)

__Inheritance:__ A class can be built on top of another one, inheriting its members and adding (or changing) behavior. The original is the __base class__ (or parent), and the new one is the __derived class__ (or child). Inheritance models an __"is a"__ relationship: a `Warrior` is a `Character`.

__Polymorphism:__ Means "many forms": code written for the base class works with any derived class, and each one behaves in its own way. In C++, this requires two things: marking the base method as __virtual__, and calling it through a __pointer or reference__ to the base class:

```cpp
#include <algorithm>
#include <iostream>
#include <string>

class Character {
public:
    Character(const std::string& name, int health) : name_(name), health_(health) {}
    virtual ~Character() = default;    // a base class with virtual functions needs this (see below)

    const std::string& name() const { return name_; }
    int health() const { return health_; }
    void takeDamage(int amount) { health_ = std::max(0, health_ - amount); }

    // virtual: derived classes may override it, and the right version is chosen at runtime
    virtual void attack(Character& target) {
        std::cout << name_ << " punches " << target.name() << " for 1 damage\n";
        target.takeDamage(1);
    }
    virtual std::string describe() const { return "an ordinary character"; }

protected:                             // accessible in this class and in derived classes
    std::string name_;

private:                               // derived classes can't touch it directly
    int health_;
};

class Warrior : public Character {     // Warrior "is a" Character
public:
    explicit Warrior(const std::string& name) : Character(name, 120) {}   // calls the base constructor

    void attack(Character& target) override {   // override: "I'm replacing a virtual method"
        std::cout << name_ << " swings a sword at " << target.name() << " for 15 damage\n";
        target.takeDamage(15);
    }
    std::string describe() const override { return "a brave warrior"; }
};

class Mage : public Character {
public:
    explicit Mage(const std::string& name) : Character(name, 70) {}

    void attack(Character& target) override {
        if (mana_ >= 10) {
            mana_ -= 10;
            std::cout << name_ << " casts a fireball at " << target.name() << " for 25 damage\n";
            target.takeDamage(25);
        } else {
            Character::attack(target);  // out of mana: fall back to the base class version
        }
    }
    std::string describe() const override {
        return "a mage with " + std::to_string(mana_) + " mana";
    }

private:
    int mana_ = 20;
};

int main() {
    Warrior brakka("Brakka");
    Mage ilsa("Ilsa");
    Character dummy("Training Dummy", 200);

    Character* party[] = {&brakka, &ilsa};   // base class pointers to different derived objects

    for (int round = 1; round <= 3; round++) {
        std::cout << "-- Round " << round << '\n';
        for (Character* member : party) {
            member->attack(dummy);           // calls Warrior::attack or Mage::attack
        }
    }
    for (const Character* member : party) {
        std::cout << member->name() << " is " << member->describe() << '\n';
    }
    std::cout << dummy.name() << " has " << dummy.health() << " HP left\n";
}
```

The loop doesn't know (or care) whether each member is a `Warrior` or a `Mage`. Tomorrow you can add an `Archer` class, and that loop keeps working without a single change. That's the real power of polymorphism.

__What virtual changes:__ Without `virtual`, the method called depends on the type of the pointer (decided at compile time). With `virtual`, it depends on the real type of the object (decided at runtime):

```cpp
#include <iostream>

class Animal {
public:
    void nameStatic() const { std::cout << "Animal\n"; }           // not virtual
    virtual void nameVirtual() const { std::cout << "Animal\n"; }  // virtual
    virtual ~Animal() = default;
};

class Dog : public Animal {
public:
    void nameStatic() const { std::cout << "Dog\n"; }   // hides the base version (no override)
    void nameVirtual() const override { std::cout << "Dog\n"; }
};

int main() {
    Dog dog;
    Animal& ref = dog;     // a reference to the base class, but the object is a Dog
    ref.nameStatic();      // Animal: chosen by the type of the reference
    ref.nameVirtual();     // Dog: chosen by the type of the object
}
```

Always write `override` when overriding. If you make a mistake in the signature (a missing `const`, a different parameter type), `override` turns a silent bug into a compile error.

__Abstract classes and pure virtual functions:__ Sometimes a base class only exists to define an interface, and creating an object of it makes no sense. A method declared with `= 0` is __pure virtual__: it has no implementation in the base class, and every concrete derived class must implement it. A class with at least one pure virtual method is __abstract__, and can't be instantiated:

```cpp
#include <iostream>

class Pickup {                                   // abstract: an interface for all pickups
public:
    virtual ~Pickup() = default;
    virtual const char* name() const = 0;        // pure virtual
    virtual void apply(int& health, int& score) const = 0;
};

class HealthPotion : public Pickup {
public:
    const char* name() const override { return "Health Potion"; }
    void apply(int& health, int&) const override { health += 25; }
};

class Coin final : public Pickup {               // final: no class can derive from Coin
public:
    const char* name() const override { return "Coin"; }
    void apply(int&, int& score) const override { score += 10; }
};

int main() {
    // Pickup generic;                           // error: Pickup is abstract
    HealthPotion potion;
    Coin coin;
    const Pickup* found[] = {&coin, &potion, &coin};

    int health = 50, score = 0;
    for (const Pickup* pickup : found) {
        pickup->apply(health, score);
        std::cout << "Picked up: " << pickup->name() << '\n';
    }
    std::cout << "Health: " << health << ", score: " << score << '\n';
}
```

__Always give polymorphic base classes a virtual destructor:__ When an object of a derived class is deleted through a pointer to its base class (very common, as you'll see in Chapter 18), only a `virtual` destructor guarantees that the derived class's destructor runs too. Without it, the behavior is undefined, and resources owned by the derived class leak. The rule is simple: if a class has any virtual function, give it `virtual ~ClassName() = default;`.

__How virtual works under the hood:__ Remember the table of function pointers from Chapter 11? That's exactly what the compiler builds for you. Each class with virtual functions gets a hidden table (the __vtable__) with pointers to its versions of each virtual function, and each object stores a hidden pointer to the table of its class. A virtual call looks up the function in the table at runtime:

```mermaid
---
config:
  flowchart:
    wrappingWidth: 1000
---
flowchart LR
    W["brakka<br/>(a Warrior object)<br/>hidden vtable pointer<br/>name_, health_"] --> WT["Warrior's vtable<br/>attack: Warrior::attack<br/>describe: Warrior::describe"]
    M["ilsa<br/>(a Mage object)<br/>hidden vtable pointer<br/>name_, health_, mana_"] --> MT["Mage's vtable<br/>attack: Mage::attack<br/>describe: Mage::describe"]
```

That indirection has a tiny cost, which is why C++ makes `virtual` opt-in instead of the default.

__Composition over inheritance:__ Inheritance is powerful, but deep hierarchies become rigid. Often, it's better for an object to __have__ parts (composition: a `Player` has a `Health`, has an `Inventory`) than to __be__ something. Ask yourself: is it really an "is a" relationship, or a "has a" one?

__Casting down the hierarchy:__ If you have a `Character*` and need to know if it's really a `Mage`, `dynamic_cast<Mage*>(ptr)` returns a valid pointer if it is, and `nullptr` if it isn't. Needing it often is a sign that a virtual function would be a better design.

> __Unreal Engine connection:__ Inheritance and polymorphism are the backbone of Unreal. Every class you create derives from an engine class, and you customize behavior by overriding virtual functions like `BeginPlay()` and `Tick(float DeltaTime)`, calling the parent version with `Super::BeginPlay();`. Unreal also has its own casting function, `Cast<AEnemy>(SomeActor)`, which returns `nullptr` when the object isn't of that type. And composition is everywhere too: actors are built from __components__ (a mesh component, a collision component, a movement component).

A small part of Unreal's class hierarchy, where `AMyHero` would be a class of your own:

```mermaid
classDiagram
    UObject <|-- AActor
    AActor <|-- APawn
    APawn <|-- ACharacter
    ACharacter <|-- AMyHero
    UObject <|-- UActorComponent
    UActorComponent <|-- USceneComponent
    USceneComponent <|-- UPrimitiveComponent
```

---

### 16. Operator overloading and templates (C++)

__Operator overloading:__ C++ lets you define what operators like `+`, `==` or `<<` mean for your own types. Used well, it makes code read like math. A 2D vector is the classic example: in a game, `position += velocity * deltaTime;` is much clearer than `position = vec2_add(position, vec2_scale(velocity, deltaTime));`

```cpp
#include <cmath>
#include <iostream>

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;

    // Member operators: the left operand is the object itself
    Vec2 operator+(const Vec2& other) const { return {x + other.x, y + other.y}; }
    Vec2 operator-(const Vec2& other) const { return {x - other.x, y - other.y}; }
    Vec2 operator*(float scalar) const { return {x * scalar, y * scalar}; }

    Vec2& operator+=(const Vec2& other) {   // compound operators modify the object...
        x += other.x;
        y += other.y;
        return *this;                       // ...and return it, so they can be chained
    }

    bool operator==(const Vec2& other) const = default;   // C++20: compare member by member

    float length() const { return std::sqrt(x * x + y * y); }
};

// Free functions: needed when the left operand isn't a Vec2
Vec2 operator*(float scalar, const Vec2& v) { return v * scalar; }

std::ostream& operator<<(std::ostream& out, const Vec2& v) {   // lets std::cout print a Vec2
    return out << '(' << v.x << ", " << v.y << ')';
}

int main() {
    Vec2 position{1.0f, 2.0f};
    Vec2 velocity{0.5f, -1.0f};
    float deltaTime = 2.0f;

    position += velocity * deltaTime;
    std::cout << "position:      " << position << '\n';            // (2, 0)
    std::cout << "2 * velocity:  " << 2.0f * velocity << '\n';     // (1, -2)
    std::cout << "speed:         " << velocity.length() << '\n';
    std::cout << std::boolalpha << "at (2, 0)?     " << (position == Vec2{2.0f, 0.0f}) << '\n';
}
```

A few rules and good practices:

* You can't create new operators or change their precedence, only define what existing ones do for your types.
* Keep the expected meaning: `+` should add, `==` should compare. Surprising operators make code harder to read, not easier.
* Most operators can be members or free functions. `<<` for streams must be a free function, because the left side is the stream.
* In C++20, writing `= default` for `==` generates `!=` too, and the "spaceship operator" `<=>` can generate `<`, `<=`, `>` and `>=` at once (Chapter 22).

__Templates:__ In Chapter 11, `qsort` used `void*` to work with any type, losing all type safety. C++ solves this with __templates__: you write code once, with a placeholder for the type, and the compiler generates a version for each type you use it with. Everything is checked at compile time, and there's no runtime cost.

__Function templates:__

```cpp
#include <iostream>
#include <string>

template <typename T>               // T is a placeholder for a type
T maxOf(T a, T b) {
    return a > b ? a : b;
}

template <typename T>
void printTwice(const T& value) {
    std::cout << value << ' ' << value << '\n';
}

int main() {
    std::cout << maxOf(3, 7) << '\n';                  // T deduced as int
    std::cout << maxOf(2.5, 1.5) << '\n';              // T deduced as double
    std::cout << maxOf<std::string>("apple", "pear") << '\n';  // T given explicitly
    // maxOf(3, 2.5);               // error: is T int or double? It must be the same type
    std::cout << maxOf<double>(3, 2.5) << '\n';        // OK: T is double, 3 converts

    printTwice(42);
    printTwice(std::string("echo"));
}
```

__Class templates:__ Containers are the most common use of class templates. Here is a fixed-capacity stack that works with any type. Besides the type `T`, it takes a __non-type template parameter__, the capacity, which is a value known at compile time:

```cpp
#include <cstddef>
#include <iostream>
#include <string>

template <typename T, std::size_t Capacity>
class FixedStack {
public:
    bool push(const T& value) {
        if (size_ == Capacity) {
            return false;
        }
        items_[size_++] = value;
        return true;
    }

    void pop() {
        if (size_ > 0) {
            --size_;
        }
    }

    const T& top() const { return items_[size_ - 1]; }
    bool isEmpty() const { return size_ == 0; }
    std::size_t size() const { return size_; }

private:
    T items_[Capacity];
    std::size_t size_ = 0;
};

int main() {
    FixedStack<int, 3> numbers;              // a stack of up to 3 ints
    numbers.push(10);
    numbers.push(20);
    numbers.push(30);
    std::cout << std::boolalpha << "4th push worked? " << numbers.push(40) << '\n';  // false

    FixedStack<std::string, 8> undoHistory;  // the same template, a completely different type
    undoHistory.push("move left");
    undoHistory.push("pick up gem");
    while (!undoHistory.isEmpty()) {
        std::cout << "Undo: " << undoHistory.top() << '\n';
        undoHistory.pop();
    }
}
```

__Templates live in headers:__ The compiler needs the template's full code to generate a version for each type, at the moment the template is used. That's why templates are usually written entirely in header files, unlike normal functions, which are only declared there.

__Template error messages:__ When something goes wrong inside a template, compilers may print very long error messages. Don't panic: look for the first error, and for the line in __your__ code that triggered it ("required from here"). C++20 __concepts__ (Chapter 22) make these errors much clearer.

> __Unreal Engine connection:__ You'll use both features from day one. `FVector` overloads operators, so moving an actor is written as `NewLocation = GetActorLocation() + GetActorForwardVector() * Speed * DeltaTime;`. And templates are everywhere: `TArray<int32>`, `TMap<FName, int32>`, `TSubclassOf<AActor>`, `Cast<ACharacter>(Actor)`, `CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"))`.

---

### 17. Standard Template Library (STL) (C++)

The __Standard Template Library__ is the part of the C++ standard library made of three pieces that work together: __containers__ (class templates that store collections of objects), __iterators__ (objects that walk through containers) and __algorithms__ (function templates that work on any container through iterators). Thanks to it, you'll rarely need raw arrays, `malloc` or hand-written sorting functions in C++.

__std::vector: the container you'll use 90% of the time__

A `std::vector` is a dynamic array: its elements are stored contiguously (like a C array), but it grows automatically and manages its own memory. It's the growable array from Chapter 8, done right:

```cpp
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> items = {"sword", "shield"};

    items.push_back("potion");          // adds a copy to the end
    items.emplace_back("lantern");      // builds the element directly at the end

    std::cout << "Items: " << items.size() << '\n';
    std::cout << "First: " << items[0] << ", last: " << items.back() << '\n';

    items.erase(items.begin() + 1);     // removes the element at index 1 ("shield")
    items.pop_back();                   // removes the last element ("lantern")

    for (const std::string& item : items) {   // range-based for loop
        std::cout << "- " << item << '\n';
    }

    std::vector<int> scores(5, 0);      // 5 elements, all 0
    scores[2] = 70;
    // scores[10] = 1;                  // no bounds check: undefined behavior
    // scores.at(10) = 1;               // bounds check: throws std::out_of_range (Chapter 21)

    // A 2D grid: a vector of vectors
    std::vector<std::vector<char>> grid(3, std::vector<char>(5, '.'));
    grid[1][2] = '@';
    for (const auto& row : grid) {
        for (char cell : row) {
            std::cout << cell;
        }
        std::cout << '\n';
    }

    std::vector<int> big;
    big.reserve(1000);                  // pre-allocates room, avoiding repeated reallocations
    std::cout << "size " << big.size() << ", capacity " << big.capacity() << '\n';
}
```

__Other sequence containers:__ `std::array<T, N>` is a fixed-size array that knows its size and can be copied and compared (prefer it over C arrays). `std::deque` is fast at adding and removing at both ends. `std::list` is a doubly-linked list, rarely the best choice on modern hardware.

__std::string, again:__ `std::string` is a container of characters, with many handy methods:

```cpp
#include <cctype>
#include <iostream>
#include <string>

int main() {
    std::string message = "The dragon guards the gold";

    std::size_t pos = message.find("dragon");         // index of the first match
    if (pos != std::string::npos) {                   // npos means "not found"
        message.replace(pos, 6, "troll");
    }
    std::cout << message << '\n';                     // The troll guards the gold
    std::cout << message.substr(4, 5) << '\n';        // troll

    message += "!";                                   // append
    for (char& c : message) {                         // strings are iterable
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    std::cout << message << '\n';

    int level = std::stoi("42");                      // string -> int
    std::string label = "Level " + std::to_string(level + 1);   // int -> string
    std::cout << label << '\n';
}
```

__Associative containers: std::map and std::unordered_map__

A __map__ stores key-value pairs and finds values by key very quickly. `std::map` keeps the keys sorted, and `std::unordered_map` (a hash table) is usually faster, but has no order:

```cpp
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>

int main() {
    std::map<std::string, int> inventory;

    inventory["potion"] += 3;      // [] creates the key (with value 0) if it doesn't exist
    inventory["arrow"] = 20;
    inventory["gem"] = 2;
    inventory["potion"] -= 1;

    for (const auto& [item, count] : inventory) {   // sorted by key: arrow, gem, potion
        std::cout << item << ": " << count << '\n';
    }

    if (inventory.contains("arrow")) {              // C++20 (before it: find(...) != end())
        std::cout << "We have arrows!\n";
    }
    inventory.erase("gem");
    std::cout << "Different items: " << inventory.size() << '\n';

    std::unordered_map<std::string, int> damageByWeapon = {
        {"dagger", 4}, {"sword", 10}, {"hammer", 14},
    };
    auto it = damageByWeapon.find("sword");         // find doesn't create missing keys
    if (it != damageByWeapon.end()) {
        std::cout << it->first << " deals " << it->second << " damage\n";
    }
}
```

The `const auto& [item, count]` syntax is a __structured binding__ (C++17): it unpacks each key-value pair into two named variables. We'll see more in Chapter 22.

__Sets, pairs and adapters:__ `std::set` (and `std::unordered_set`) store unique values, perfect for questions like "has the player visited this room?". `std::pair` and `std::tuple` group two or more values without declaring a struct. And the __container adapters__ give a restricted interface over another container: `std::stack` (last in, first out: undo history), `std::queue` (first in, first out: events waiting to be processed) and `std::priority_queue` (always gives you the largest element first: the open list in A* pathfinding):

```cpp
#include <iostream>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <utility>

int main() {
    std::set<std::string> visitedRooms;
    visitedRooms.insert("hall");
    visitedRooms.insert("cellar");
    visitedRooms.insert("hall");                   // duplicate: ignored
    std::cout << "Rooms visited: " << visitedRooms.size() << '\n';   // 2

    std::pair<std::string, int> best{"Ada", 990};
    std::cout << best.first << " has " << best.second << " points\n";

    std::queue<std::string> events;
    events.push("door opened");
    events.push("enemy spotted");
    while (!events.empty()) {
        std::cout << "Event: " << events.front() << '\n';
        events.pop();
    }

    std::stack<int> undo;
    undo.push(1);
    undo.push(2);
    std::cout << "Undo action " << undo.top() << '\n';  // 2 (last in, first out)

    std::priority_queue<int> threats;
    for (int t : {3, 9, 1, 7}) {
        threats.push(t);
    }
    std::cout << "Biggest threat: " << threats.top() << '\n';  // 9
}
```

__Choosing a container:__ The "Big O" notation in the table describes how the cost grows with the number of elements (n): O(1) means constant time no matter the size, O(log n) grows very slowly, and O(n) grows proportionally.

| Container | Access by index | Find a value | Insert/remove at the end | Insert/remove in the middle | Use it when |
|---|---|---|---|---|---|
| `std::vector` | O(1) | O(n) | O(1)* | O(n) | Default choice for any list of things |
| `std::array` | O(1) | O(n) | (fixed size) | (fixed size) | The size is known at compile time |
| `std::deque` | O(1) | O(n) | O(1) | O(n) | You add and remove at both ends |
| `std::map` / `std::set` | (no index) | O(log n) | | O(log n) | You need lookups by key and sorted order |
| `std::unordered_map` / `std::unordered_set` | (no index) | O(1)* | | O(1)* | You need the fastest lookups by key |

(*) On average. When in doubt, start with `std::vector`: its contiguous memory makes it extremely fast in practice, even in cases where the table suggests otherwise.

> __Unreal Engine connection:__ Unreal has its own containers, designed for the engine's memory system and its reflection (so they can be used with `UPROPERTY()` and in Blueprints). The concepts are the same ones you've just learned:
>
> | Standard C++ | Unreal Engine |
> |---|---|
> | `std::vector<T>` | `TArray<T>` |
> | `std::map` / `std::unordered_map` | `TMap<K, V>` |
> | `std::set` / `std::unordered_set` | `TSet<T>` |
> | `std::string` | `FString` (plus `FName` and `FText`) |
> | `std::pair` / `std::tuple` | `TPair` / `TTuple` |
> | `std::optional` | `TOptional` |
> | `std::function` | `TFunction` |

---

### 18. Memory management: RAII and smart pointers (C++)

__new and delete:__ C++ replaces `malloc`/`free` with the operators `new` and `delete`. Besides allocating memory, `new` calls the constructor, and `delete` calls the destructor:

```cpp
#include <iostream>

struct Enemy {
    Enemy() { std::cout << "Enemy created\n"; }
    ~Enemy() { std::cout << "Enemy destroyed\n"; }
};

int main() {
    Enemy* boss = new Enemy();       // heap allocation + constructor
    delete boss;                     // destructor + deallocation

    int* numbers = new int[10]{};    // an array on the heap (all zeros)
    numbers[3] = 7;
    std::cout << numbers[3] << '\n';
    delete[] numbers;                // arrays need delete[], not delete
}
```

But manual `new`/`delete` has all the problems of `malloc`/`free` from Chapter 8, and one more: if a function returns early, or an exception is thrown (Chapter 21) before the `delete`, the memory leaks. In modern C++, you'll __almost never write new and delete yourself__. Instead, you'll use RAII.

__RAII (Resource Acquisition Is Initialization):__ The idea behind the awkward name is simple and powerful: __tie the lifetime of a resource to the lifetime of an object__. The constructor acquires the resource, the destructor releases it. Since C++ guarantees that destructors run when objects go out of scope (whether the function ends normally, returns early or throws an exception), the resource is __always__ released, automatically. It works for any resource, not only memory:

```cpp
#include <cstdio>
#include <iostream>
#include <stdexcept>

class LogFile {
public:
    explicit LogFile(const char* path) : file_(std::fopen(path, "w")) {   // acquire
        if (file_ == nullptr) {
            throw std::runtime_error("could not open the log file");
        }
        std::cout << "File opened\n";
    }

    ~LogFile() {                                                       // release
        std::fclose(file_);
        std::cout << "File closed\n";
    }

    LogFile(const LogFile&) = delete;              // forbid copies: two objects closing
    LogFile& operator=(const LogFile&) = delete;   // the same file would be a bug

    void write(const char* text) { std::fputs(text, file_); }

private:
    std::FILE* file_;
};

bool saveProgress(int level) {
    LogFile log("progress.txt");
    log.write("Saving...\n");
    if (level < 0) {
        return false;          // early return: the file is still closed automatically
    }
    log.write("Saved!\n");
    return true;
}                              // the destructor runs here, closing the file

int main() {
    saveProgress(3);
    saveProgress(-1);
}
```

You've already used several RAII classes: `std::string` and `std::vector` free their memory in their destructors, and `std::ifstream` / `std::ofstream` close their files. That's why we never had to clean up after them.

__Smart pointers:__ For objects that need to live on the heap (polymorphic objects, big objects, objects whose lifetime isn't tied to a single scope), the `<memory>` header provides __smart pointers__: RAII classes that own a heap object and delete it automatically.

__std::unique_ptr - exclusive ownership:__ A `unique_ptr` is the __only__ owner of its object. It can't be copied (that would create two owners), but ownership can be __moved__ to another `unique_ptr`. It has zero overhead compared to a raw pointer, so it should be your default choice:

```cpp
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

class Enemy {
public:
    explicit Enemy(const std::string& name) : name_(name) { std::cout << "+ " << name_ << '\n'; }
    virtual ~Enemy() { std::cout << "- " << name_ << '\n'; }
    virtual void act() const { std::cout << name_ << " waits\n"; }

protected:
    std::string name_;
};

class Archer : public Enemy {
public:
    using Enemy::Enemy;   // reuse Enemy's constructor
    void act() const override { std::cout << name_ << " shoots an arrow\n"; }
};

void inspect(const Enemy& enemy) {   // functions that don't take ownership receive
    enemy.act();                     // a reference (or a raw pointer, if it can be null)
}

int main() {
    std::unique_ptr<Enemy> boss = std::make_unique<Enemy>("Dragon");   // allocate + own
    inspect(*boss);

    // std::unique_ptr<Enemy> copy = boss;           // error: can't copy a unique_ptr
    std::unique_ptr<Enemy> newOwner = std::move(boss);   // transfer ownership
    std::cout << std::boolalpha << "boss is empty: " << (boss == nullptr) << '\n';

    // A polymorphic collection: the vector owns all the enemies
    std::vector<std::unique_ptr<Enemy>> wave;
    wave.push_back(std::make_unique<Archer>("Archer 1"));
    wave.push_back(std::make_unique<Enemy>("Goblin"));
    wave.push_back(std::make_unique<Archer>("Archer 2"));

    for (const auto& enemy : wave) {
        enemy->act();
    }
    wave.erase(wave.begin());          // removing it from the vector deletes it
    std::cout << "End of main\n";
}                                      // everything left is deleted automatically
```

__std::shared_ptr - shared ownership:__ Sometimes several objects need to keep the same object alive, and none of them is clearly "the" owner. A `shared_ptr` keeps a __reference count__: each copy increases it, each destroyed copy decreases it, and when it reaches zero, the object is deleted. It's more expensive than `unique_ptr` (the count must be updated safely), so use it only when ownership is really shared.

__std::weak_ptr - observing without owning:__ A `weak_ptr` points to an object managed by `shared_ptr`s without keeping it alive. To use it, you call `lock()`, which gives you a `shared_ptr` if the object still exists, or an empty one if it's gone. It's ideal for "I'd like to know about this object, but I don't own it", and it breaks __reference cycles__ (two objects holding `shared_ptr`s to each other would never be deleted):

```cpp
#include <iostream>
#include <memory>
#include <string>

struct Texture {
    explicit Texture(const std::string& file) : file(file) { std::cout << "Loaded " << file << '\n'; }
    ~Texture() { std::cout << "Unloaded " << file << '\n'; }
    std::string file;
};

struct Sprite {
    std::shared_ptr<Texture> texture;       // several sprites share one texture
};

int main() {
    std::weak_ptr<Texture> observer;
    {
        auto texture = std::make_shared<Texture>("hero.png");
        Sprite a{texture};
        Sprite b{texture};
        observer = texture;                  // doesn't increase the count
        std::cout << "Owners: " << texture.use_count() << '\n';   // 3

        if (auto locked = observer.lock()) { // still alive?
            std::cout << "Texture is alive: " << locked->file << '\n';
        }
    }   // texture, a and b are destroyed: count reaches 0, Texture is unloaded

    std::cout << std::boolalpha << "Expired: " << observer.expired() << '\n';   // true
}
```

```mermaid
---
config:
  flowchart:
    wrappingWidth: 1000
---
flowchart TD
    Q1{"Can the object simply live<br/>on the stack or inside<br/>another object?"} -- Yes --> A1["Use a plain object<br/>(no pointer at all)"]
    Q1 -- No --> Q2{"Is there one clear owner?"}
    Q2 -- Yes --> A2["std::unique_ptr<br/>(created with std::make_unique)"]
    Q2 -- "No, ownership is shared" --> A3["std::shared_ptr<br/>(created with std::make_shared)"]
    A3 --> A4["Observers that must not keep it alive:<br/>std::weak_ptr"]
    A2 --> A5["Code that only uses it (doesn't own it):<br/>a reference or a raw pointer"]
```

The modern C++ guidelines in one sentence: __prefer plain objects, then unique_ptr, then shared_ptr; use raw pointers and references only to use objects you don't own; and never write a naked new/delete__.

> __Unreal Engine connection:__ This is one area where Unreal works differently. Classes derived from `UObject` (actors, components, assets) are managed by Unreal's __garbage collector__: you create them with `NewObject<T>()`, or `GetWorld()->SpawnActor<T>()` for actors, never with `new`, and you never `delete` them. For the garbage collector to know that your object is still being used, pointer members to `UObject`s must be marked with `UPROPERTY()` (written as `UPROPERTY() TObjectPtr<UMyThing> Thing;`), and `TWeakObjectPtr` plays the role of `weak_ptr`. For your own non-`UObject` classes, Unreal has `TUniquePtr`, `TSharedPtr` and `TWeakPtr`, which work like the standard ones.

---

### 19. Copy semantics and move semantics (C++)

__Copy semantics:__ When you copy an object (`Buffer b = a;` or passing it by value), C++ calls its __copy constructor__. When you assign to an existing object (`b = a;`), it calls the __copy assignment operator__. If you don't write them, the compiler generates versions that copy each member. That's perfect for members like `int` and `std::string`, but a disaster for a raw pointer that owns memory: both objects end up pointing to the __same__ block (a __shallow copy__), and both destructors try to delete it (a double free).

__Move semantics:__ Copying is often wasteful. If the source object is a temporary (or about to be destroyed anyway), why copy a million elements when we could simply __steal__ its memory, by copying a pointer? C++11 added __move semantics__ for exactly that, with a __move constructor__ and a __move assignment operator__. The class below owns heap memory through a raw pointer (on purpose, to show the mechanics) and prints which operation runs:

```cpp
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <utility>

class Buffer {
public:
    explicit Buffer(std::size_t size) : size_(size), data_(new int[size]{}) {
        std::cout << "  constructor (" << size_ << " ints)\n";
    }

    ~Buffer() { delete[] data_; }

    // Copy constructor: a new object as a deep copy of another
    Buffer(const Buffer& other) : size_(other.size_), data_(new int[other.size_]) {
        std::copy(other.data_, other.data_ + size_, data_);
        std::cout << "  copy constructor (allocates and copies " << size_ << " ints)\n";
    }

    // Copy assignment: an existing object becomes a deep copy of another
    Buffer& operator=(const Buffer& other) {
        if (this != &other) {                       // protect against "a = a"
            int* newData = new int[other.size_];
            std::copy(other.data_, other.data_ + other.size_, newData);
            delete[] data_;
            data_ = newData;
            size_ = other.size_;
        }
        std::cout << "  copy assignment\n";
        return *this;
    }

    // Move constructor: steals the other object's memory
    Buffer(Buffer&& other) noexcept
        : size_(std::exchange(other.size_, 0)), data_(std::exchange(other.data_, nullptr)) {
        std::cout << "  move constructor (just copies a pointer)\n";
    }

    // Move assignment: releases our memory, then steals the other's
    Buffer& operator=(Buffer&& other) noexcept {
        if (this != &other) {
            delete[] data_;
            size_ = std::exchange(other.size_, 0);
            data_ = std::exchange(other.data_, nullptr);
        }
        std::cout << "  move assignment\n";
        return *this;
    }

    std::size_t size() const { return size_; }

private:
    std::size_t size_;
    int* data_;
};

Buffer makeBuffer() {
    Buffer temp(500);
    return temp;               // no copy here: see "copy elision" below
}

int main() {
    std::cout << "a:\n";
    Buffer a(1'000'000);       // ' is a digit separator (C++14), for readability

    std::cout << "b = a (copy):\n";
    Buffer b = a;

    std::cout << "c = std::move(a) (move):\n";
    Buffer c = std::move(a);
    std::cout << "  a.size() after being moved from: " << a.size() << '\n';

    std::cout << "b = c (copy assignment):\n";
    b = c;

    std::cout << "b = makeBuffer() (move assignment from a temporary):\n";
    b = makeBuffer();
}
```

(`std::exchange(x, newValue)` sets `x` to `newValue` and returns its old value, a handy shortcut for "take it and leave something else behind".)

__lvalues, rvalues and &&:__ Roughly speaking, an __lvalue__ is something with a name and an address that persists (a variable), and an __rvalue__ is a temporary that is about to disappear (the result of `makeBuffer()`, or of `a + b`). A parameter of type `Buffer&&` (an __rvalue reference__) binds only to rvalues, which is how the compiler knows when it's safe to call the move version instead of the copy version.

__std::move doesn't move anything:__ It's just a cast that says "treat this lvalue as an rvalue: I don't need its value anymore". The actual moving happens in the move constructor or move assignment it unlocks. After being moved from, an object is in a __valid but unspecified__ state: you can assign a new value to it or destroy it, but don't rely on its contents.

__Copy elision:__ When a function returns a local object by value (like `makeBuffer`), the compiler builds it directly in the caller's memory, with no copy and no move at all. So returning big objects by value is cheap in C++, and you should __not__ write `return std::move(temp);` (it actually prevents this optimization).

__noexcept matters:__ When a `std::vector` grows, it must transfer its elements to the new memory block. It only uses your move constructor if it's marked `noexcept`. Otherwise, it copies, to stay safe in case a move throws an exception halfway. So always mark move operations `noexcept`.

__The Rule of Three, the Rule of Five and the Rule of Zero:__

* __Rule of Three:__ if a class needs a custom destructor, copy constructor or copy assignment, it probably needs all three (because it manages a resource).
* __Rule of Five:__ since C++11, add the move constructor and move assignment to that list.
* __Rule of Zero (the best one):__ design your classes so they need __none__ of them, by storing resources in members that already manage themselves (`std::vector`, `std::string`, `std::unique_ptr`). The compiler-generated versions then do the right thing automatically:

```cpp
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

class Buffer {                 // the same Buffer, following the Rule of Zero
public:
    explicit Buffer(std::size_t size) : data_(size) {}
    std::size_t size() const { return data_.size(); }

private:
    std::vector<int> data_;    // copies, moves and cleanup are all handled by std::vector
};

int main() {
    Buffer a(1000);
    Buffer b = a;              // deep copy, for free
    Buffer c = std::move(a);   // efficient move, for free
    std::cout << b.size() << ' ' << c.size() << '\n';
}
```

__How to pass parameters:__

| Situation | How to pass | Example |
|---|---|---|
| Small, cheap to copy (`int`, `float`, `Vec2`, pointers) | By value | `void move(Vec2 delta)` |
| Large, and the function only reads it | By `const` reference | `void print(const std::string& text)` |
| The function must modify the caller's object | By (non-const) reference | `void heal(Player& player)` |
| The function will keep its own copy (a "sink") | By value, then `std::move` it into place | `void setName(std::string name) { name_ = std::move(name); }` |
| The function takes ownership of a heap object | `std::unique_ptr<T>` by value | `void addEnemy(std::unique_ptr<Enemy> enemy)` |

> __Unreal Engine connection:__ Unreal's containers and strings support move semantics too, and Unreal has its own version of `std::move`, called `MoveTemp()`. You'll see it in engine code, for example `Items.Add(MoveTemp(NewItem));`. And the parameter-passing rules above are exactly the ones used in Unreal code: `const FString&` and `const FVector&` for inputs, plain values for small types.

---

### 20. Lambdas, iterators and algorithms (C++)

__Lambdas:__ A __lambda__ is a function without a name, written right where it's needed. It's the modern replacement for the function pointers and callbacks of Chapter 11. The syntax is `[captures](parameters) { body }`:

```cpp
#include <functional>
#include <iostream>
#include <string>

int main() {
    auto square = [](int x) { return x * x; };          // stored in a variable
    std::cout << square(5) << '\n';                      // 25

    int bonus = 10;
    auto addBonus = [bonus](int score) { return score + bonus; };   // captures a copy of bonus
    std::cout << addBonus(90) << '\n';                   // 100

    int total = 0;
    auto addToTotal = [&total](int value) { total += value; };      // captures a reference
    addToTotal(5);
    addToTotal(7);
    std::cout << "total: " << total << '\n';             // 12

    auto nextId = [count = 0]() mutable { return ++count; };   // its own internal state
    nextId();
    nextId();
    std::cout << "id: " << nextId() << '\n';             // 3

    auto printAnything = [](const auto& value) { std::cout << value << '\n'; };  // generic
    printAnything(3.14);
    printAnything(std::string("works with any type"));

    // std::function can store any callable with a given signature
    std::function<int(int, int)> operation = [](int a, int b) { return a * b; };
    std::cout << operation(6, 7) << '\n';                // 42
}
```

__Captures:__ The brackets say which variables from the surrounding scope the lambda can use, and how:

| Capture | Meaning |
|---|---|
| `[]` | Captures nothing |
| `[x]` | A copy of `x` (made when the lambda is created) |
| `[&x]` | A reference to `x` (sees later changes, and can modify it) |
| `[=]` | Copies of everything it uses |
| `[&]` | References to everything it uses |
| `[this]` | Lets a lambda inside a method access the object's members |
| `[name = expression]` | Creates a new variable for the lambda (C++14) |

Be careful with references: if a lambda captures a local variable by reference and is called after that variable is gone (for example, a callback stored for later), it accesses dead memory. When a lambda outlives the current scope, capture by value.

__Iterators:__ An iterator is an object that points to an element of a container, and knows how to move to the next one. Every container provides `begin()` (the first element) and `end()` (one position __past__ the last element, so a loop stops when it reaches `end()`). They work like the pointers we used to walk arrays in Chapter 7: `*it` accesses the element and `++it` moves forward. The range-based `for` loop is built on them:

```cpp
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    std::vector<int> values = {10, 20, 30};

    // What a range-based for loop does behind the scenes:
    for (auto it = values.begin(); it != values.end(); ++it) {
        *it += 1;                                    // modify through the iterator
        std::cout << *it << ' ';
    }
    std::cout << '\n';

    // Every container works the same way, even the ones that aren't arrays
    std::map<std::string, int> ages = {{"Ada", 36}, {"Alan", 41}};
    for (auto it = ages.begin(); it != ages.end(); ++it) {
        std::cout << it->first << " is " << it->second << '\n';
    }
}
```

Ps. __Iterator invalidation:__ changing a container's structure can make existing iterators (and pointers and references to its elements) invalid. For example, `push_back` on a vector may move all the elements to a bigger block. Don't keep iterators across operations that add or remove elements, and never add or remove elements of a vector while looping through it with a range-based `for`.

__Algorithms:__ The `<algorithm>` and `<numeric>` headers contain dozens of ready-made, well-tested and fast functions that work on any range of iterators. Combined with lambdas, they replace most hand-written loops and make the intention of the code obvious:

```cpp
#include <algorithm>
#include <iostream>
#include <iterator>
#include <numeric>
#include <string>
#include <vector>

struct Score {
    std::string player;
    int points;
};

int main() {
    std::vector<Score> scores = {
        {"Ada", 320}, {"Linus", 990}, {"Grace", 540}, {"Alan", 75}, {"Margaret", 810},
    };

    // Sort by points, highest first (the lambda says how to compare two elements)
    std::sort(scores.begin(), scores.end(),
              [](const Score& a, const Score& b) { return a.points > b.points; });

    // Find the first element that matches a condition
    auto grace = std::find_if(scores.begin(), scores.end(),
                              [](const Score& s) { return s.player == "Grace"; });
    if (grace != scores.end()) {
        std::cout << "Grace is in position " << (grace - scores.begin()) + 1 << '\n';
    }

    // Count, check, sum
    auto over500 = std::count_if(scores.begin(), scores.end(),
                                 [](const Score& s) { return s.points > 500; });
    bool anyoneUnder100 = std::any_of(scores.begin(), scores.end(),
                                      [](const Score& s) { return s.points < 100; });
    int total = std::accumulate(scores.begin(), scores.end(), 0,
                                [](int sum, const Score& s) { return sum + s.points; });
    std::cout << over500 << " players over 500, total " << total
              << ", anyone under 100? " << std::boolalpha << anyoneUnder100 << '\n';

    // Transform each element into something else (here, just the names)
    std::vector<std::string> names;
    std::transform(scores.begin(), scores.end(), std::back_inserter(names),
                   [](const Score& s) { return s.player; });

    // Remove every element that matches a condition (C++20)
    std::erase_if(scores, [](const Score& s) { return s.points < 100; });

    std::cout << "Leaderboard:\n";
    for (const auto& [player, points] : scores) {
        std::cout << "  " << player << ": " << points << '\n';
    }
    std::cout << "All players: ";
    for (const auto& name : names) {
        std::cout << name << ' ';
    }
    std::cout << '\n';
}
```

Some of the most useful algorithms:

| Algorithm | What it does |
|---|---|
| `std::sort`, `std::stable_sort` | Sort (optionally with a custom comparison) |
| `std::find`, `std::find_if` | Find the first element equal to a value / matching a condition |
| `std::count`, `std::count_if` | Count elements |
| `std::any_of`, `std::all_of`, `std::none_of` | Check a condition across all elements |
| `std::min_element`, `std::max_element` | Find the smallest / largest element |
| `std::transform` | Apply a function to each element, writing the results somewhere |
| `std::accumulate` (in `<numeric>`) | Combine all elements into one value (sum, product...) |
| `std::erase_if` (C++20) | Remove the elements matching a condition from a container |
| `std::reverse`, `std::shuffle`, `std::unique` | Reverse, shuffle randomly, remove consecutive duplicates |

Ps. Before C++20, removing elements by condition required the __erase-remove idiom__: `v.erase(std::remove_if(v.begin(), v.end(), condition), v.end());`. You'll still see it in a lot of code. C++20 also added __ranges__ versions of the algorithms, which take the whole container instead of two iterators: `std::ranges::sort(scores, std::greater{}, &Score::points);` sorts by points, highest first (Chapter 22).

> __Unreal Engine connection:__ `TArray` has many of these algorithms built in as methods that take lambdas: `Enemies.Sort(...)`, `Enemies.FindByPredicate(...)`, `Enemies.RemoveAll(...)`, `Enemies.FilterByPredicate(...)`. And lambdas are commonly bound to Unreal's delegates and timers, for example to run some code once a timer ends.

---

### 21. Exception handling and error management (C++)

__How C handles errors:__ In C, functions report errors through their return value (`fopen` returns `NULL`, `scanf` returns the number of values read) and the caller must check it, every time. It works, but it's easy to forget a check, and error-handling code gets mixed with the normal logic.

__Exceptions:__ In C++, a function that can't do its job can __throw__ an exception. Execution immediately leaves the function (and every function above it) until it reaches a `catch` block that can handle that type of exception. The normal code stays clean, and errors can't be silently ignored:

```cpp
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

double safeDivide(double a, double b) {
    if (b == 0.0) {
        throw std::invalid_argument("division by zero");   // throw an exception object
    }
    return a / b;
}

int main() {
    try {
        std::cout << safeDivide(10, 4) << '\n';     // 2.5
        std::cout << safeDivide(1, 0) << '\n';      // throws: the rest of the block is skipped
        std::cout << "This line never runs\n";
    } catch (const std::invalid_argument& error) {  // catch by const reference
        std::cout << "Invalid argument: " << error.what() << '\n';
    }

    // The standard library throws exceptions too
    std::vector<int> values = {1, 2, 3};
    try {
        std::cout << values.at(10) << '\n';         // at() checks the bounds
    } catch (const std::out_of_range& error) {
        std::cout << "Out of range: " << error.what() << '\n';
    }

    try {
        int level = std::stoi("forty-two");         // not a number
        std::cout << level << '\n';
    } catch (const std::exception& error) {         // the base class catches all standard ones
        std::cout << "Error: " << error.what() << '\n';
    }

    std::cout << "The program keeps running\n";
}
```

__The standard exception hierarchy:__ All standard exceptions derive from `std::exception`, whose `what()` method returns a description. Catching a base class also catches every class derived from it (polymorphism again), so order your `catch` blocks from the most specific to the most general:

```mermaid
classDiagram
    exception <|-- logic_error
    exception <|-- runtime_error
    exception <|-- bad_alloc
    logic_error <|-- invalid_argument
    logic_error <|-- out_of_range
    logic_error <|-- length_error
    runtime_error <|-- range_error
    runtime_error <|-- overflow_error
```

`std::logic_error` represents mistakes that could be detected before running (bad arguments), `std::runtime_error` represents problems only detectable at runtime (a missing file, a lost connection), and `std::bad_alloc` is thrown by `new` when there's no memory left.

__Custom exceptions:__ Derive from one of the standard classes (usually `std::runtime_error`) to create exceptions with a meaningful type, and maybe extra information:

```cpp
#include <iostream>
#include <stdexcept>
#include <string>

class SaveFileError : public std::runtime_error {
public:
    SaveFileError(const std::string& message, int line)
        : std::runtime_error(message + " (line " + std::to_string(line) + ")"), line_(line) {}

    int line() const { return line_; }

private:
    int line_;
};

void loadSave(const std::string& content) {
    if (content.empty()) {
        throw SaveFileError("the save file is empty", 1);
    }
    std::cout << "Loaded: " << content << '\n';
}

int main() {
    try {
        loadSave("level=3;gold=120");
        loadSave("");
    } catch (const SaveFileError& error) {
        std::cout << "Could not load the game: " << error.what() << '\n';
        std::cout << "Problem found on line " << error.line() << '\n';
    }
}
```

__Stack unwinding and RAII:__ When an exception leaves a function, the destructors of all its local objects run, in reverse order, just like when the function returns normally. This process is called __stack unwinding__, and it's why RAII is so important: with RAII, resources are released correctly even when errors happen, without any extra code:

```cpp
#include <iostream>
#include <stdexcept>

struct Resource {
    const char* name;
    explicit Resource(const char* n) : name(n) { std::cout << "acquire " << name << '\n'; }
    ~Resource() { std::cout << "release " << name << '\n'; }
};

void loadLevel() {
    Resource textures("textures");
    Resource sounds("sounds");
    throw std::runtime_error("level file is corrupted");
    // nothing below a throw runs...
}

int main() {
    try {
        loadLevel();
    } catch (const std::exception& error) {
        // ...but by the time we get here, sounds and textures were already released
        std::cout << "Error: " << error.what() << '\n';
    }
}
```

```mermaid
---
config:
  flowchart:
    wrappingWidth: 1000
---
flowchart TD
    A["main calls loadLevel()<br/>inside a try block"] --> B["loadLevel acquires<br/>textures, then sounds"]
    B --> C["throw std::runtime_error"]
    C --> D["Stack unwinding:<br/>~sounds() runs, then ~textures()"]
    D --> E["The matching catch block<br/>in main runs"]
    E --> F["The program continues<br/>after the try/catch"]
```

A few more tools:

* `throw;` (with nothing after it), inside a `catch` block, re-throws the same exception to an outer handler.
* `catch (...)` catches anything. It's useful as a last resort, for example to log an unknown error before exiting.
* Marking a function `noexcept` promises it never throws. If it does anyway, the program is terminated. Destructors and move operations should be `noexcept`.
* An exception that isn't caught anywhere terminates the program.

__Choosing the right tool for each kind of error:__

| Situation | Tool | Example |
|---|---|---|
| A real error the caller should handle (missing file, invalid data) | Exception | `throw SaveFileError(...)` |
| "No result" is a normal outcome, not an error | `std::optional` (C++17) | Searching for an item that may not exist |
| Errors are frequent and expected, or exceptions are disabled | `std::expected` (C++23) or an error code | Parsing user input |
| A bug in the program (a broken assumption) | `assert` (checked in debug builds) | `assert(index < size);` |
| Something that can be checked at compile time | `static_assert` | `static_assert(sizeof(int) == 4);` |

We'll look at `std::optional` and `std::expected` in the next chapter. `assert` comes from `<cassert>`: it stops the program with a message when its condition is false, and disappears completely from release builds (compiled with `-DNDEBUG`). `static_assert` stops the __compilation__ when its condition is false.

> __Unreal Engine connection:__ Here's an important difference: Unreal Engine __disables C++ exceptions by default__ in game code (for performance and portability reasons, as many game engines do). Instead, Unreal code uses assertion macros and return values: `check(Pointer != nullptr)` and `checkf(...)` stop the game in development builds when something that must never happen happens, `ensure(...)` and `ensureMsgf(...)` report the problem (with a call stack) and let the game continue, and functions signal failure by returning `false`, `nullptr` or an empty `TOptional`. Logging is done with `UE_LOG`. So learn exceptions (they're everywhere in standard C++ and its libraries), but know that in Unreal, the "error as a return value" style from C and the assertion style are the norm.

---

### 22. Modern C++: C++17, C++20 and C++23 (C++)

C++11 started the era of __Modern C++__, and since then the language has received a new version every three years. You've already used many modern features throughout this tutorial: `auto`, `nullptr`, `enum class`, range-based `for` loops, lambdas, smart pointers, move semantics and `constexpr` came with C++11 and C++14. This chapter is a tour of the most useful additions from the three most recent standards.

Ps. To compile the C++23 examples, use `-std=c++23` with a recent GCC or Clang, or `/std:c++latest` with MSVC. Support for the newest features varies between compilers and versions, and the "Compiler support" page at __cppreference.com__ shows exactly which feature is available where.

#### C++17

__Structured bindings, if with initializer, and CTAD:__

```cpp
#include <iostream>
#include <map>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

std::tuple<std::string, int, bool> loadPlayer() {
    return {"Ada", 7, true};
}

int main() {
    auto [name, level, isOnline] = loadPlayer();        // structured binding: unpack a tuple
    std::cout << name << " is level " << level << (isOnline ? " (online)" : "") << '\n';

    std::pair position{3, 4};                           // CTAD: deduces std::pair<int, int>
    auto [x, y] = position;
    std::cout << "x=" << x << " y=" << y << '\n';

    std::map<std::string, int> prices = {{"potion", 25}, {"arrow", 2}};
    // if with an initializer: "it" exists only inside this if/else
    if (auto it = prices.find("potion"); it != prices.end()) {
        std::cout << "A potion costs " << it->second << '\n';
    } else {
        std::cout << "No potions for sale\n";
    }

    std::vector levels{1, 2, 3};                        // CTAD: std::vector<int>
    std::cout << "Levels: " << levels.size() << '\n';
}
```

__std::optional - a value that may be missing:__ Instead of returning special values like `-1` or `nullptr` to say "nothing found", return a `std::optional<T>`: it either contains a `T` or is empty (`std::nullopt`):

```cpp
#include <iostream>
#include <optional>
#include <string>
#include <vector>

struct Item {
    std::string name;
    int value;
};

std::optional<Item> findItem(const std::vector<Item>& items, const std::string& name) {
    for (const Item& item : items) {
        if (item.name == name) {
            return item;               // a full optional
        }
    }
    return std::nullopt;               // an empty optional
}

int main() {
    std::vector<Item> chest = {{"ruby", 50}, {"key", 0}};

    if (auto found = findItem(chest, "ruby")) {          // true if it has a value
        std::cout << "Found a " << found->name << " worth " << found->value << '\n';
    }

    auto missing = findItem(chest, "crown");
    std::cout << std::boolalpha << "Has crown: " << missing.has_value() << '\n';
    std::cout << "Crown value: " << missing.value_or(Item{"none", 0}).value << '\n';
}
```

__std::variant - one of several types, safely:__ `std::variant` is the type-safe version of the tagged union from Chapter 9. It always knows which type it holds, and `std::visit` calls the right code for it:

```cpp
#include <iostream>
#include <string>
#include <type_traits>
#include <variant>
#include <vector>

struct KeyPress { char key; };
struct MouseClick { int x, y; };
struct Quit {};

using Event = std::variant<KeyPress, MouseClick, Quit>;   // an Event is one of these three

int main() {
    std::vector<Event> events = {KeyPress{'w'}, MouseClick{120, 45}, Quit{}};

    for (const Event& event : events) {
        std::visit([](const auto& e) {
            using T = std::decay_t<decltype(e)>;          // the actual type held right now
            if constexpr (std::is_same_v<T, KeyPress>) {  // if constexpr: decided at compile time
                std::cout << "Key pressed: " << e.key << '\n';
            } else if constexpr (std::is_same_v<T, MouseClick>) {
                std::cout << "Click at (" << e.x << ", " << e.y << ")\n";
            } else {
                std::cout << "Quit requested\n";
            }
        }, event);
    }

    Event last = events.back();
    std::cout << std::boolalpha << "Last is Quit: " << std::holds_alternative<Quit>(last) << '\n';
}
```

__std::string_view, [[nodiscard]] and std::filesystem:__ `std::string_view` is a lightweight, read-only "window" into text that someone else owns: it can be created from a `std::string` or a string literal without copying anything, which makes it ideal for parameters that only read text. The attribute `[[nodiscard]]` makes the compiler warn if a function's result is ignored. And `std::filesystem` (in `<filesystem>`) finally gave C++ a portable way to work with paths, files and folders:

```cpp
#include <filesystem>
#include <iostream>
#include <string>
#include <string_view>

[[nodiscard]] int countVowels(std::string_view text) {   // accepts literals and strings, no copies
    int count = 0;
    for (char c : text) {
        if (std::string_view("aeiouAEIOU").find(c) != std::string_view::npos) {
            ++count;
        }
    }
    return count;
}

int main() {
    std::string title = "The Troll Halls";
    std::cout << countVowels(title) << ' ' << countVowels("Gem Crawler") << '\n';
    // countVowels("ignored");      // warning: ignoring a [[nodiscard]] return value

    std::filesystem::path save = std::filesystem::path("saves") / "slot1.sav";
    std::cout << "Save file: " << save.filename().string()
              << ", extension: " << save.extension().string() << '\n';
}
```

#### C++20

C++20 was the biggest update since C++11. Its "big four" features are __concepts__, __ranges__, __modules__ and __coroutines__.

__Concepts - constraints for templates:__ A concept is a named set of requirements on a type. Templates can require them, which documents what they expect and turns those huge template errors into short, readable ones:

```cpp
#include <concepts>
#include <iostream>
#include <string>

template <std::integral T>                 // T must be an integer type (a standard concept)
T half(T value) {
    return value / 2;
}

template <typename T>                      // our own concept: "has a takeDamage(int) method"
concept Damageable = requires(T target, int amount) {
    target.takeDamage(amount);
};

struct Barrel {
    int health = 10;
    void takeDamage(int amount) { health -= amount; }
};

void explode(Damageable auto& target) {    // abbreviated syntax: any type satisfying Damageable
    target.takeDamage(8);
}

int main() {
    std::cout << half(9) << '\n';          // 4
    // half(9.5);                          // error: double doesn't satisfy std::integral

    Barrel barrel;
    explode(barrel);
    std::cout << "Barrel health: " << barrel.health << '\n';
    // std::string text; explode(text);    // error: std::string doesn't satisfy Damageable
}
```

__Ranges and views - composable pipelines:__ Range algorithms take whole containers instead of iterator pairs, and __views__ are lazy adapters that can be chained with `|`, like a pipeline. Nothing is copied: elements are processed one by one as you iterate:

```cpp
#include <algorithm>
#include <iostream>
#include <ranges>
#include <string>
#include <vector>

struct Enemy {
    std::string name;
    int health;
    int distance;
};

int main() {
    std::vector<Enemy> enemies = {
        {"Goblin", 30, 12}, {"Bat", 0, 3}, {"Troll", 80, 6}, {"Slime", 10, 2}, {"Ghost", 0, 9},
    };

    // Sort by distance (a projection: compare by the "distance" member)
    std::ranges::sort(enemies, {}, &Enemy::distance);

    // Names of the 2 closest enemies that are still alive
    auto closestAlive = enemies
        | std::views::filter([](const Enemy& e) { return e.health > 0; })
        | std::views::transform([](const Enemy& e) { return e.name; })
        | std::views::take(2);

    for (const std::string& name : closestAlive) {
        std::cout << name << '\n';          // Slime, Troll
    }

    for (int i : std::views::iota(1, 6)) { // the numbers 1 to 5, generated lazily
        std::cout << i << ' ';
    }
    std::cout << '\n';
}
```

__The spaceship operator, designated initializers, std::span and std::format:__

```cpp
#include <compare>
#include <format>
#include <iostream>
#include <span>
#include <string>
#include <vector>

struct Version {
    int major = 0;
    int minor = 0;
    auto operator<=>(const Version&) const = default;   // generates <, <=, >, >=, == and !=
};

struct Settings {
    int width = 1280;
    int height = 720;
    bool fullscreen = false;
    float volume = 0.8f;
};

int sum(std::span<const int> values) {                 // a view over ANY contiguous sequence
    int total = 0;
    for (int v : values) {
        total += v;
    }
    return total;
}

int main() {
    std::cout << std::boolalpha << (Version{5, 3} < Version{5, 4}) << '\n';   // true

    Settings settings{.width = 1920, .height = 1080, .fullscreen = true};    // named fields
    std::cout << std::format("{}x{} fullscreen={} volume={:.0f}%\n", settings.width,
                             settings.height, settings.fullscreen, settings.volume * 100);

    int raw[] = {1, 2, 3};
    std::vector<int> vec = {4, 5, 6};
    std::cout << sum(raw) << ' ' << sum(vec) << '\n';   // the same function takes both

    std::string file = "level_02.map";
    std::cout << file.starts_with("level") << ' ' << file.ends_with(".map") << '\n';
    std::cout << std::format("{:>8}|{:<8}|{:^8}|{:05}\n", "right", "left", "center", 42);
}
```

`std::format` brings Python-like formatting to C++: `{}` placeholders are type-safe (no more mismatched `%d`), and format specs like `{:.2f}` or `{:>8}` control precision and alignment.

__Modules and coroutines:__ __Modules__ (`import`/`export`) are designed to replace header files, making builds faster and avoiding macro leaks between files. __Coroutines__ are functions that can pause and resume (`co_await`, `co_yield`, `co_return`), useful for asynchronous code and generators. Both are powerful, but build tool support for modules and the library support around coroutines were still maturing for a long time, so in everyday code you'll still mostly see headers.

#### C++23

__std::print, std::expected and std::ranges::to:__

```cpp
#include <expected>
#include <print>
#include <ranges>
#include <string>
#include <vector>

enum class ParseError { Empty, NotANumber, OutOfRange };

// Returns either an int or a ParseError: errors as values, no exceptions
std::expected<int, ParseError> parseLevel(const std::string& text) {
    if (text.empty()) {
        return std::unexpected(ParseError::Empty);
    }
    int value = 0;
    for (char c : text) {
        if (c < '0' || c > '9') {
            return std::unexpected(ParseError::NotANumber);
        }
        value = value * 10 + (c - '0');
        if (value > 99) {
            return std::unexpected(ParseError::OutOfRange);
        }
    }
    return value;
}

int main() {
    std::println("Hello from C++{}!", 23);              // print + a new line, with format syntax

    for (const std::string input : {"42", "", "abc", "500"}) {
        auto result = parseLevel(input);
        if (result) {
            std::println("'{}' -> level {}", input, *result);
        } else {
            std::println("'{}' -> error code {}", input, static_cast<int>(result.error()));
        }
    }

    // ranges::to turns a view into a real container
    auto squares = std::views::iota(1, 6)
                 | std::views::transform([](int n) { return n * n; })
                 | std::ranges::to<std::vector>();
    std::println("squares: {}", squares);               // print can format containers
}
```

Other C++23 additions you may meet: __deducing this__ (an explicit object parameter that simplifies some class designs), `import std;` (the whole standard library as a single module), `std::mdspan` (multidimensional views) and `std::flat_map`.

__What's next: C++26:__ The next standard, C++26, brings __static reflection__ (code that inspects types at compile time, something Unreal has always implemented with its own macros and code generator), __contracts__ (preconditions and postconditions on functions) and `std::execution` (a framework for asynchronous and parallel work). Compilers are adding support for these features gradually.

> __Unreal Engine connection:__ Recent Unreal Engine 5 versions compile C++ with the C++20 standard by default, so you can use language features like concepts, designated initializers, structured bindings and lambdas in your game code. For library types, Unreal code usually prefers the engine's own equivalents (`TOptional`, `TVariant`, `TArray`, `FString::Printf`...), which integrate with the editor, Blueprints and the garbage collector.

---

### 23. Final chapter: Building a small game (Gem Crawler)

Time to put it all together! In this chapter, we'll build __Gem Crawler__, a small turn-based dungeon game that runs in the terminal. It's intentionally simple (no graphics library to install, no engine), so that every line of code uses only what you've learned in this tutorial. But it's organized the way real games are: a game loop, entities with polymorphic behavior, levels loaded from data, and clear ownership of every object.

The complete source code is in the [game](game) folder of this repository, ready to be compiled. This chapter walks through every file.

__The rules:__

* You are the `@`. Press `w`, `a`, `s` or `d` to move one tile. The move happens as soon as you press the key, with no need to press Enter. Every move is one turn, and `q` quits.
* Collect every gem (`$`) to open the exit. The exit is shown as `X` while sealed, and as `E` once it's open. Walk into it to finish the level.
* Bats (`b`) flutter around randomly. Trolls (`T`) are slow (they move every other turn), but they chase you when you get close.
* Bumping into an enemy (or being bumped by one) defeats it, but costs you health: 1 HP for a bat, 2 HP for a troll. You have 5 HP, and you recover 2 HP after each level.
* Finish both levels to win. Your remaining health gives you bonus points!

This is what a game session looks like (in a real terminal, it's in color):

```
GEM CRAWLER  |  Level 1/2: The Damp Cellar
HP [#####]   Gems 0/5   Score 0   Turn 0

######################
#@....#.......$......#
#.##..#..####.####...#
#.#$..#..#..b....#...#
#.#...#..#.......#.$.#
#.##.##..###..####...#
#..........$.........#
#.####.#####.######..#
#$.....b.....#....T.X#
######################

@ you   $ gem   X sealed exit   E open exit   b bat (1 dmg)   T troll (2 dmg)

> Collect every gem ($) to open the exit, then walk into it (E).

Move with W A S D (no need to press Enter). Q quits.
```

__What we'll use, and where:__

| Technique | Chapter | Where it appears in the game |
|---|---|---|
| Header and source files, include guards, separate compilation | 10 | Every module is split into `.h` and `.cpp` files |
| Conditional compilation (`#ifdef`) | 10 | `Console.cpp` has separate code for Windows and for Linux/macOS, to enable colors and read single key presses |
| `enum class` and `switch` | 9, 12 | `Tile`, `EnemyKind` and the game `State` |
| Namespaces | 12 | `Dir::Up`, `console::clear()`, an anonymous namespace in `Game.cpp` |
| Classes, constructors and encapsulation | 13, 14 | `Level` validates itself when built, `Player` protects its health |
| Inheritance, virtual functions, abstract classes | 15 | `Entity` → `Player` and `Enemy` → `Bat` and `Troll` |
| Operator overloading | 16 | `Vec2` supports `+`, `-`, `==` and `<<` |
| Class templates | 16 | `Grid<T>` stores both the level's tiles and the frame being drawn |
| STL containers | 17 | `std::vector`, `std::string`, `std::array` |
| RAII and `std::unique_ptr` | 18 | The `Game` owns the enemies through `std::vector<std::unique_ptr<Enemy>>` |
| Move semantics | 19 | `std::move` when storing the level list and messages |
| Lambdas and algorithms | 20 | `std::erase_if`, `std::ranges::find_if`, `std::ranges::min_element`, `std::ranges::copy_if` |
| Exceptions | 21 | `LevelError` for broken levels, caught in `main` |
| `std::optional`, `= default` comparisons | 22 | Reading keys and mapping them to directions, comparing `Vec2`s |

__Project structure:__

```
game/
├── CMakeLists.txt     build configuration (CMake)
└── src/
    ├── main.cpp       entry point and error handling
    ├── Game.h/.cpp    the game loop, the rules and the rendering
    ├── Entity.h/.cpp  Entity, Player, Enemy, Bat and Troll
    ├── Level.h/.cpp   tiles, level parsing and validation
    ├── Levels.h       the level maps (pure data)
    ├── Grid.h         a 2D grid class template
    ├── Vec2.h         2D positions and directions
    └── Console.h/.cpp terminal helpers (clearing the screen, colors)
```

__The architecture:__ The `Game` class is the conductor: it owns the current `Level`, the `Player` and all the enemies, and runs the game loop. All creatures share the abstract `Entity` base class, and each type of enemy decides its own moves by overriding `decideMove`:

```mermaid
classDiagram
    class Game {
        -Level level_
        -Player player_
        -vector~unique_ptr~Enemy~~ enemies_
        +run()
        -handleKey(key)
        -movePlayer(direction) bool
        -updateEnemies()
        -render()
    }
    class Level {
        +tileAt(position) Tile
        +isWalkable(position) bool
        +playerStart() Vec2
        +enemySpawns()
    }
    class Grid~T~ {
        +inBounds(position) bool
        +at(position) T
    }
    class Entity {
        <<abstract>>
        +position() Vec2
        +glyph()* char
        +name()* string
    }
    class Player {
        +health() int
        +takeDamage(amount)
        +heal(amount)
    }
    class Enemy {
        <<abstract>>
        +damage()* int
        +decideMove(info)* Vec2
    }
    Entity <|-- Player
    Entity <|-- Enemy
    Enemy <|-- Bat
    Enemy <|-- Troll
    Game *-- Level
    Game *-- Player
    Game *-- Enemy
    Level *-- Grid
```

__The game loop:__ Since the game is turn-based, each repetition of the loop waits for the player to press a key. As soon as a key is pressed, the player moves, and every enemy gets its turn:

```mermaid
---
config:
  flowchart:
    wrappingWidth: 1000
---
flowchart TD
    A["Load level 1"] --> B["Render the map,<br/>the HUD and messages"]
    B --> C["Wait for a key press<br/>(w, a, s or d)"]
    C --> D["Move the player"]
    D --> E["Each enemy decides and<br/>makes its move (polymorphism)"]
    E --> F["Check collisions,<br/>remove defeated enemies"]
    F --> G{"Level complete?"}
    G -- "Yes, more levels" --> H["Load the next level<br/>+50 points, +2 HP"]
    H --> B
    G -- No --> I{"Dead, won<br/>or quit?"}
    I -- No --> B
    I -- Yes --> J["Show the final score"]
```

Let's go through the code, from the smallest building blocks to the complete game.

#### Step 1: Vec2.h - positions and directions

Everything in a grid game has a position, so we start with a tiny `Vec2` struct holding integer coordinates. Thanks to operator overloading, moving is as simple as `position + Dir::Up`. The comparison operator is generated with `= default` (C++20), and a `namespace` groups the four directions. Notice that `Dir::All` is a `std::array`, so we can loop over the directions or pass them to algorithms:

__game/src/Vec2.h__

```cpp
#pragma once

#include <array>
#include <cstdlib>
#include <ostream>

// A position (or a direction) on the grid.
// Unreal Engine has FIntPoint and FVector for this same job.
struct Vec2 {
    int x = 0;
    int y = 0;

    // Operator overloading (Chapter 16): lets us write "position + direction"
    constexpr Vec2 operator+(Vec2 other) const { return {x + other.x, y + other.y}; }
    constexpr Vec2 operator-(Vec2 other) const { return {x - other.x, y - other.y}; }

    // C++20: "= default" asks the compiler to write == (and !=) for us
    constexpr bool operator==(const Vec2&) const = default;
};

// Lets us print a Vec2 with: std::cout << position;
inline std::ostream& operator<<(std::ostream& out, Vec2 v) {
    return out << '(' << v.x << ", " << v.y << ')';
}

// Number of steps between two cells when moving only up, down, left or right
inline int manhattanDistance(Vec2 a, Vec2 b) {
    return std::abs(a.x - b.x) + std::abs(a.y - b.y);
}

// The four directions a creature can move in (Chapter 12: namespaces)
namespace Dir {
    inline constexpr Vec2 None{0, 0};
    inline constexpr Vec2 Up{0, -1};
    inline constexpr Vec2 Down{0, 1};
    inline constexpr Vec2 Left{-1, 0};
    inline constexpr Vec2 Right{1, 0};
    inline constexpr std::array<Vec2, 4> All{Up, Down, Left, Right};
}
```

#### Step 2: Grid.h - a class template

The level is a 2D grid of tiles, and when we draw a frame we need a 2D grid of characters. Instead of writing that twice, `Grid<T>` is a class template that works for both. It stores the cells in a single `std::vector`, row after row, and converts a `Vec2` into an index (`y * width + x`). Following the standard library's style, `operator[]` is fast and unchecked, while `at()` checks the bounds and throws an exception. It's a template, so all of its code lives in the header:

__game/src/Grid.h__

```cpp
#pragma once

#include <cstddef>
#include <stdexcept>
#include <vector>

#include "Vec2.h"

// A 2D grid that can store any type T (Chapter 16: class templates).
// The cells live in one contiguous std::vector, row after row.
template <typename T>
class Grid {
public:
    Grid() = default;
    Grid(int width, int height, const T& fill)
        : width_(width), height_(height),
          cells_(static_cast<std::size_t>(width) * static_cast<std::size_t>(height), fill) {}

    int width() const { return width_; }
    int height() const { return height_; }

    bool inBounds(Vec2 p) const {
        return p.x >= 0 && p.y >= 0 && p.x < width_ && p.y < height_;
    }

    // Fast access, no checks (like std::vector::operator[])
    T& operator[](Vec2 p) { return cells_[indexOf(p)]; }
    const T& operator[](Vec2 p) const { return cells_[indexOf(p)]; }

    // Safe access: throws if p is outside the grid (like std::vector::at)
    T& at(Vec2 p) {
        if (!inBounds(p)) {
            throw std::out_of_range("Grid::at - position outside the grid");
        }
        return (*this)[p];
    }

private:
    std::size_t indexOf(Vec2 p) const {
        return static_cast<std::size_t>(p.y) * static_cast<std::size_t>(width_) +
               static_cast<std::size_t>(p.x);
    }

    int width_ = 0;
    int height_ = 0;
    std::vector<T> cells_;
};
```

#### Step 3: Level.h and Level.cpp - data, validation and exceptions

A level designer writes maps as plain text (you'll see them in Step 6). The `Level` class turns that text into tiles, remembers where the player and the enemies start, and counts the gems. The constructor __validates__ the map and throws a `LevelError` if something is wrong. That's an important design idea: a `Level` object either exists in a valid state, or doesn't exist at all. Notice how `LevelError` inherits the constructors of `std::runtime_error` with a single `using` line:

__game/src/Level.h__

```cpp
#pragma once

#include <stdexcept>
#include <string>
#include <vector>

#include "Grid.h"
#include "Vec2.h"

// Scoped enums (Chapter 12): Tile::Wall can't be confused with any other "Wall"
enum class Tile { Floor, Wall, Gem, Exit };
enum class EnemyKind { Bat, Troll };

struct EnemySpawn {
    EnemyKind kind;
    Vec2 position;
};

// The raw description of a level, exactly as a level designer typed it
struct LevelData {
    std::string name;
    std::vector<std::string> rows;
};

// Thrown when a level map is malformed (Chapter 21: custom exceptions)
class LevelError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;  // reuse the base class constructors
};

class Level {
public:
    Level() = default;
    explicit Level(const LevelData& data);  // parses the map, throws LevelError if invalid

    const std::string& name() const { return name_; }
    int width() const { return tiles_.width(); }
    int height() const { return tiles_.height(); }

    // Anything outside the map counts as a wall, so nobody can walk off the edge
    Tile tileAt(Vec2 p) const { return tiles_.inBounds(p) ? tiles_[p] : Tile::Wall; }
    void setTile(Vec2 p, Tile tile) { tiles_.at(p) = tile; }
    bool isWalkable(Vec2 p) const { return tileAt(p) != Tile::Wall; }

    Vec2 playerStart() const { return playerStart_; }
    const std::vector<EnemySpawn>& enemySpawns() const { return enemySpawns_; }
    int totalGems() const { return totalGems_; }

private:
    std::string name_;
    Grid<Tile> tiles_;
    Vec2 playerStart_;
    std::vector<EnemySpawn> enemySpawns_;
    int totalGems_ = 0;
};
```

The parsing is a nested loop over rows and columns (Chapter 5) with a `switch` on each character. The error message for unknown symbols is built with a `std::ostringstream`, a stream that writes into a string, which lets us reuse the `operator<<` we wrote for `Vec2`:

__game/src/Level.cpp__

```cpp
#include "Level.h"

#include <sstream>

Level::Level(const LevelData& data) : name_(data.name) {
    const std::vector<std::string>& rows = data.rows;
    if (rows.empty() || rows.front().empty()) {
        throw LevelError("level '" + data.name + "' is empty");
    }

    const int width = static_cast<int>(rows.front().size());
    const int height = static_cast<int>(rows.size());
    tiles_ = Grid<Tile>(width, height, Tile::Floor);

    int playerCount = 0;
    int exitCount = 0;

    for (int y = 0; y < height; ++y) {
        const std::string& row = rows[static_cast<std::size_t>(y)];
        if (static_cast<int>(row.size()) != width) {
            throw LevelError("level '" + data.name + "': row " + std::to_string(y) +
                             " has a different width from the first row");
        }

        for (int x = 0; x < width; ++x) {
            const Vec2 pos{x, y};
            const char symbol = row[static_cast<std::size_t>(x)];

            switch (symbol) {
                case '#': tiles_[pos] = Tile::Wall; break;
                case '.': break;  // already a floor
                case '$': tiles_[pos] = Tile::Gem; ++totalGems_; break;
                case 'E': tiles_[pos] = Tile::Exit; ++exitCount; break;
                case '@': playerStart_ = pos; ++playerCount; break;
                case 'b': enemySpawns_.push_back({EnemyKind::Bat, pos}); break;
                case 'T': enemySpawns_.push_back({EnemyKind::Troll, pos}); break;
                default: {
                    // Our operator<< for Vec2 makes building this message easy
                    std::ostringstream message;
                    message << "level '" << data.name << "': unknown symbol '" << symbol
                            << "' at " << pos;
                    throw LevelError(message.str());
                }
            }
        }
    }

    if (playerCount != 1) {
        throw LevelError("level '" + data.name + "' needs exactly one player start '@'");
    }
    if (exitCount == 0) {
        throw LevelError("level '" + data.name + "' has no exit 'E'");
    }
    if (totalGems_ == 0) {
        throw LevelError("level '" + data.name + "' has no gems '$'");
    }
}
```

#### Step 4: Entity.h and Entity.cpp - inheritance and polymorphism

Here is the class hierarchy. `Entity` is abstract: it holds a position and declares the pure virtual functions `glyph()` and `name()`. `Player` adds health (encapsulated: only `takeDamage` and `heal` can change it). `Enemy` is also abstract, and adds `damage()` and `decideMove()`, the "brain" that each type of enemy implements in its own way. The `TurnInfo` struct bundles everything an enemy may look at to make its decision, passed by `const` reference:

__game/src/Entity.h__

```cpp
#pragma once

#include <random>
#include <string>

#include "Level.h"
#include "Vec2.h"

// Everything that lives on the map and is not a tile.
// It plays the role of Unreal's AActor: it has a position and can be drawn.
class Entity {
public:
    explicit Entity(Vec2 position) : position_(position) {}
    virtual ~Entity() = default;  // polymorphic base classes need a virtual destructor

    Vec2 position() const { return position_; }
    void setPosition(Vec2 position) { position_ = position; }

    virtual char glyph() const = 0;        // the character used to draw it
    virtual std::string name() const = 0;  // used in messages

protected:
    Vec2 position_;
};

class Player : public Entity {
public:
    static constexpr int kMaxHealth = 5;

    explicit Player(Vec2 position = {}) : Entity(position) {}

    char glyph() const override { return '@'; }
    std::string name() const override { return "you"; }

    int health() const { return health_; }
    bool isDead() const { return health_ <= 0; }
    void takeDamage(int amount);
    void heal(int amount);

private:
    int health_ = kMaxHealth;  // encapsulated: only takeDamage() can lower it
};

// Everything an enemy may look at when deciding what to do this turn
struct TurnInfo {
    const Level& level;
    Vec2 playerPosition;
    std::mt19937& rng;
};

// Base class for every AI-controlled creature (like an AI-controlled Pawn in Unreal)
class Enemy : public Entity {
public:
    using Entity::Entity;  // inherit Entity's constructor

    bool isAlive() const { return alive_; }
    void kill() { alive_ = false; }

    virtual int damage() const = 0;
    // Returns the direction the enemy wants to move this turn (Dir::None to stay)
    virtual Vec2 decideMove(const TurnInfo& info) = 0;

private:
    bool alive_ = true;
};

// Bats flutter around at random
class Bat : public Enemy {
public:
    using Enemy::Enemy;

    char glyph() const override { return 'b'; }
    std::string name() const override { return "bat"; }
    int damage() const override { return 1; }
    Vec2 decideMove(const TurnInfo& info) override;
};

// Trolls are slow (they move every other turn) but chase you when they see you
class Troll : public Enemy {
public:
    using Enemy::Enemy;

    char glyph() const override { return 'T'; }
    std::string name() const override { return "troll"; }
    int damage() const override { return 2; }
    Vec2 decideMove(const TurnInfo& info) override;

private:
    static constexpr int kSightRange = 8;
    bool resting_ = false;
};
```

The AI is where lambdas and algorithms shine. The bat collects the directions that don't lead into a wall with `std::ranges::copy_if` and picks one with a random number generator from `<random>` (more robust than C's `rand()`). The troll uses `std::ranges::min_element` with a __projection__: a lambda that scores each direction by the distance it would leave between the troll and the player. The troll also has some state of its own (`resting_`), which is why `decideMove` isn't a `const` method:

__game/src/Entity.cpp__

```cpp
#include "Entity.h"

#include <algorithm>
#include <iterator>
#include <limits>
#include <vector>

// Both functions keep health between 0 and kMaxHealth (Chapter 14: encapsulation)
void Player::takeDamage(int amount) {
    health_ = std::max(0, health_ - amount);
}

void Player::heal(int amount) {
    health_ = std::min(kMaxHealth, health_ + amount);
}

Vec2 Bat::decideMove(const TurnInfo& info) {
    // Keep only the directions that don't lead into a wall (Chapter 20: algorithms + lambdas)
    std::vector<Vec2> options;
    std::ranges::copy_if(Dir::All, std::back_inserter(options),
                         [&](Vec2 d) { return info.level.isWalkable(position_ + d); });

    if (options.empty()) {
        return Dir::None;
    }

    // ...and pick one of them at random
    std::uniform_int_distribution<std::size_t> pick(0, options.size() - 1);
    return options[pick(info.rng)];
}

Vec2 Troll::decideMove(const TurnInfo& info) {
    resting_ = !resting_;  // move, rest, move, rest...
    const int distance = manhattanDistance(position_, info.playerPosition);
    if (resting_ || distance > kSightRange) {
        return Dir::None;
    }

    // Score each direction by how close it would take us to the player.
    // Walls get the worst possible score, so they are never chosen.
    auto distanceAfter = [&](Vec2 d) {
        const Vec2 next = position_ + d;
        return info.level.isWalkable(next) ? manhattanDistance(next, info.playerPosition)
                                           : std::numeric_limits<int>::max();
    };

    // std::ranges::min_element with a "projection": compare directions by distanceAfter(d)
    const Vec2 best = *std::ranges::min_element(Dir::All, {}, distanceAfter);
    return distanceAfter(best) < distance ? best : Dir::None;
}
```

#### Step 5: Console.h and Console.cpp - platform-specific code

Two parts of the game depend on the operating system, so they get a module of their own.

__Colors and clearing the screen:__ The game prints __ANSI escape codes__: special character sequences that start with `\x1b[` and that terminals interpret as commands. Linux and macOS terminals understand them by default. On Windows, they must be enabled through a Windows API call, which only exists there, so it's wrapped in `#ifdef _WIN32` (Chapter 10). On other systems, `enableAnsiCodes()` simply does nothing.

__Reading one key at a time:__ `std::cin` only receives what you type after you press Enter, because the terminal holds each line until then (that's what lets you fix typos with Backspace). A game needs each key the moment it's pressed, and the C++ standard library has no way to ask for that, so `readKey()` uses each system's own API:

* On __Windows__, `_getch()` (from `<conio.h>`) waits for one key and returns it immediately, without printing it. Arrows and function keys send two codes (the first one is 0 or 0xE0), so the second one is read and discarded.
* On __Linux and macOS__, the terminal is configured through the POSIX __termios__ API. Just while waiting for the key, we turn off "canonical mode" (the line buffering) and "echo" (printing what is typed), read the key with `read()`, and then put the original settings back. `ISIG` is turned off too, so Ctrl+C arrives as a normal key (code 3) and the game can quit cleanly, instead of being killed while the terminal is still in that special mode.

When the input doesn't come from a keyboard (for example `echo ddds | ./gem_crawler 42`), both versions just read the next character from `std::cin`. That's handy for testing the game with a fixed list of moves:

__game/src/Console.h__

```cpp
#pragma once

#include <optional>

// Small platform-specific helpers for the terminal (Chapter 10: header + source file)
namespace console {

// Turns on support for ANSI escape codes (colors, clearing the screen).
// Only needed on Windows; on Linux and macOS terminals support them already.
void enableAnsiCodes();

// Clears the terminal and moves the cursor to the top-left corner
void clear();

// Waits for a single key press and returns it right away: no need to press Enter,
// and the key isn't printed on the screen. Special keys (like the arrows) return '\0'.
// Returns std::nullopt when there is no more input (or on Ctrl+C in Linux and macOS).
std::optional<char> readKey();

}  // namespace console
```

__game/src/Console.cpp__

```cpp
#include "Console.h"

#include <cstdio>
#include <iostream>

// Conditional compilation (Chapter 10): each operating system has its own way of
// talking to the terminal, so only one of these blocks is compiled
#ifdef _WIN32
    #define WIN32_LEAN_AND_MEAN  // skip the rarely used parts of windows.h
    #define NOMINMAX             // stop windows.h from defining min and max macros
    #include <windows.h>
    #include <conio.h>           // _getch: reads one key, without Enter and without echo
    #include <io.h>              // _isatty
#else
    #include <termios.h>         // terminal settings (POSIX: Linux and macOS)
    #include <unistd.h>          // read, isatty, STDIN_FILENO
#endif

namespace console {

namespace {

// When the input isn't a keyboard (for example "echo ddds | gem_crawler"), there's no
// terminal to configure: just read the next character, skipping spaces and new lines
std::optional<char> readFromStream() {
    char key = '\0';
    if (std::cin >> key) {
        return key;
    }
    return std::nullopt;
}

}  // namespace

void enableAnsiCodes() {
#ifdef _WIN32
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(output, &mode)) {
        SetConsoleMode(output, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
#endif
}

void clear() {
    // "\x1b[2J" clears the screen, "\x1b[H" moves the cursor to the top-left corner
    std::cout << "\x1b[2J\x1b[H";
}

std::optional<char> readKey() {
#ifdef _WIN32
    if (!_isatty(_fileno(stdin))) {
        return readFromStream();
    }
    const int key = _getch();
    if (key == 0 || key == 0xE0) {  // arrows and function keys send two codes...
        _getch();                   // ...so we discard the second one
        return '\0';
    }
    return static_cast<char>(key);
#else
    if (!isatty(STDIN_FILENO)) {
        return readFromStream();
    }

    // By default, the terminal keeps what you type until you press Enter ("canonical
    // mode") and prints every key ("echo"). We turn both off just while we wait
    termios original{};
    tcgetattr(STDIN_FILENO, &original);
    termios raw = original;
    raw.c_lflag &= ~(ICANON | ECHO | ISIG);  // ISIG off: Ctrl+C arrives as a key (code 3)
    raw.c_cc[VMIN] = 1;                      // read() returns after at least 1 byte...
    raw.c_cc[VTIME] = 0;                     // ...and waits for as long as it takes
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);

    char bytes[8] = {};  // an arrow key arrives as several bytes at once: ESC [ A
    const ssize_t count = read(STDIN_FILENO, bytes, sizeof bytes);

    tcsetattr(STDIN_FILENO, TCSANOW, &original);  // always give the terminal back as it was

    if (count <= 0 || bytes[0] == 3 || bytes[0] == 4) {  // no input, Ctrl+C or Ctrl+D
        return std::nullopt;
    }
    if (bytes[0] == '\x1b' && count > 1) {  // an escape sequence: arrows and other special keys
        return '\0';
    }
    return bytes[0];
#endif
}

}  // namespace console
```

#### Step 6: Levels.h - the level data

Keeping data separate from code is a good habit in game development: here, designing a new level means drawing it with characters, without touching any logic. Try changing the maps, or adding a third level to the list. If you make a mistake, like a row with a different width or a level without an exit, the `Level` constructor will tell you exactly what's wrong when the game starts:

__game/src/Levels.h__

```cpp
#pragma once

#include <vector>

#include "Level.h"

// Legend:  # wall   . floor   @ player start   $ gem   E exit   b bat   T troll
// Every row of a level must have the same width.
inline std::vector<LevelData> makeLevels() {
    return {
        {"The Damp Cellar",
         {
             "######################",
             "#@....#.......$......#",
             "#.##..#..####.####...#",
             "#.#$..#..#..b....#...#",
             "#.#...#..#.......#.$.#",
             "#.##.##..###..####...#",
             "#..........$.........#",
             "#.####.#####.######..#",
             "#$.....b.....#....T.E#",
             "######################",
         }},
        {"The Troll Halls",
         {
             "##########################",
             "#@...#.......#.....T....$#",
             "#.#..#..###..#..#####....#",
             "#.#.....#$#.....#...#..b.#",
             "#.####..#.#..####.$.#....#",
             "#....#....#.........#.####",
             "####.####.######.####....#",
             "#$.b......#....T.....$...#",
             "#.####.##.#.##########.#.#",
             "#......#$.....b........#E#",
             "##########################",
         }},
    };
}
```

#### Step 7: Game.h and Game.cpp - the game loop and the rules

The `Game` class brings everything together. Look at the member variables: the game __owns__ its level and player as plain members, and its enemies through `std::vector<std::unique_ptr<Enemy>>`, since they are polymorphic (each element may be a `Bat` or a `Troll`). When a level is loaded, `enemies_.clear()` deletes the old enemies automatically. `enemyAt` returns a plain `Enemy*`: a __non-owning__ pointer, meaning "here it is, but it isn't yours" (Chapter 18):

__game/src/Game.h__

```cpp
#pragma once

#include <cstddef>
#include <memory>
#include <random>
#include <string>
#include <vector>

#include "Entity.h"
#include "Level.h"

class Game {
public:
    Game(std::vector<LevelData> levels, unsigned int seed);

    // Plays until the player wins, loses or quits
    void run();

private:
    enum class State { Playing, LevelComplete, Won, Lost, Quit };

    void loadLevel(std::size_t index);
    void handleKey(char key);
    bool movePlayer(Vec2 direction);  // returns false if the move didn't use up a turn
    void updateEnemies();
    void collide(Enemy& enemy);
    Enemy* enemyAt(Vec2 position);  // non-owning pointer, nullptr if nobody is there
    void log(std::string message);
    void render() const;

    std::vector<LevelData> levels_;
    std::size_t levelIndex_ = 0;
    Level level_;
    Player player_;
    std::vector<std::unique_ptr<Enemy>> enemies_;  // the Game owns its enemies
    std::mt19937 rng_;
    State state_ = State::Playing;
    int gemsCollected_ = 0;
    int score_ = 0;
    int turn_ = 0;
    std::vector<std::string> messages_;  // what happened since the last key press
};
```

Now the implementation. Some highlights to look for as you read it:

* __`run()`__ is the game loop: render, wait for a key with `console::readKey()`, handle it, check if the level is complete.
* __`directionForKey`__ returns a `std::optional<Vec2>`: unknown keys simply produce "no direction".
* __`makeEnemy`__ is a tiny __factory__: it turns `EnemySpawn` data into real objects with `std::make_unique`.
* __`updateEnemies()`__ calls `decideMove` on each enemy without knowing its concrete type (polymorphism), then removes the defeated ones with `std::erase_if` and a lambda. It plays the same role as Unreal calling `Tick()` on every actor.
* __`render()`__ draws the tiles into a `Grid<char>` (a "frame buffer"), draws the entities on top, writes the whole screen into a `std::ostringstream`, and only then prints everything at once. The screen is redrawn on every key press, and one big print keeps it from flickering. Real games also build each frame in a buffer before showing it.

__game/src/Game.cpp__

```cpp
#include "Game.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <optional>
#include <sstream>
#include <string_view>
#include <utility>

#include "Console.h"
#include "Grid.h"

namespace {  // anonymous namespace: these helpers are private to this .cpp file

// Chapter 22: std::optional says "maybe there is a direction, maybe not"
std::optional<Vec2> directionForKey(char key) {
    switch (std::tolower(static_cast<unsigned char>(key))) {
        case 'w': return Dir::Up;
        case 's': return Dir::Down;
        case 'a': return Dir::Left;
        case 'd': return Dir::Right;
        default:  return std::nullopt;
    }
}

// A tiny "factory": turns the data from the level into real objects
std::unique_ptr<Enemy> makeEnemy(const EnemySpawn& spawn) {
    switch (spawn.kind) {
        case EnemyKind::Bat:   return std::make_unique<Bat>(spawn.position);
        case EnemyKind::Troll: return std::make_unique<Troll>(spawn.position);
    }
    throw LevelError("unknown enemy kind");
}

char glyphForTile(Tile tile, bool exitOpen) {
    switch (tile) {
        case Tile::Wall:  return '#';
        case Tile::Gem:   return '$';
        case Tile::Exit:  return exitOpen ? 'E' : 'X';
        case Tile::Floor: return '.';
    }
    return '?';
}

std::string_view colorFor(char glyph) {
    switch (glyph) {
        case '@': return "\x1b[92m";  // bright green
        case '$': return "\x1b[93m";  // bright yellow
        case 'E': return "\x1b[96m";  // bright cyan
        case 'X': return "\x1b[36m";  // dark cyan
        case 'b': return "\x1b[95m";  // magenta
        case 'T': return "\x1b[91m";  // bright red
        case '#': return "\x1b[90m";  // gray
        default:  return "\x1b[0m";   // terminal default
    }
}

}  // namespace

Game::Game(std::vector<LevelData> levels, unsigned int seed)
    : levels_(std::move(levels)), rng_(seed) {
    if (levels_.empty()) {
        throw LevelError("the game has no levels");
    }
    // Fail fast: parse every level now, so a broken level 2 is reported before we start
    for (const LevelData& data : levels_) {
        [[maybe_unused]] const Level check(data);
    }
}

void Game::run() {
    console::enableAnsiCodes();
    loadLevel(0);
    log("Collect every gem ($) to open the exit, then walk into it (E).");

    // The game loop: draw, read input, update... until the game is over
    while (state_ == State::Playing) {
        render();

        const std::optional<char> key = console::readKey();  // returns as soon as a key is pressed
        if (!key) {  // no more input
            state_ = State::Quit;
            break;
        }
        messages_.clear();
        handleKey(*key);

        if (state_ == State::LevelComplete) {
            score_ += 50;
            if (levelIndex_ + 1 < levels_.size()) {
                loadLevel(levelIndex_ + 1);
                player_.heal(2);
                log("Level complete! +50 points and +2 HP. Welcome to " + level_.name() + ".");
            } else {
                state_ = State::Won;
            }
        }
    }

    render();
    switch (state_) {
        case State::Won:
            score_ += player_.health() * 20;
            std::cout << "\nYou escaped with every gem! Health bonus: +"
                      << player_.health() * 20 << ". Final score: " << score_ << '\n';
            break;
        case State::Lost:
            std::cout << "\nYou were defeated on turn " << turn_ << ". Final score: " << score_ << '\n';
            break;
        default:
            std::cout << "\nSee you next time! Score: " << score_ << '\n';
            break;
    }
}

void Game::loadLevel(std::size_t index) {
    levelIndex_ = index;
    level_ = Level(levels_[index]);
    player_.setPosition(level_.playerStart());
    gemsCollected_ = 0;
    state_ = State::Playing;

    enemies_.clear();  // unique_ptr deletes the old enemies for us (Chapter 18: RAII)
    for (const EnemySpawn& spawn : level_.enemySpawns()) {
        enemies_.push_back(makeEnemy(spawn));
    }
}

void Game::handleKey(char key) {
    if (key == 'q' || key == 'Q') {
        state_ = State::Quit;
        return;
    }

    const std::optional<Vec2> direction = directionForKey(key);
    if (!direction) {
        log("Use W, A, S and D to move, or Q to quit.");
        return;
    }

    if (movePlayer(*direction)) {
        ++turn_;
        if (state_ == State::Playing) {
            updateEnemies();
        }
    }
}

bool Game::movePlayer(Vec2 direction) {
    const Vec2 target = player_.position() + direction;

    if (!level_.isWalkable(target)) {
        log("You bump into a wall.");
        return false;  // bumping into a wall doesn't cost a turn
    }
    if (Enemy* enemy = enemyAt(target)) {
        collide(*enemy);  // attacking doesn't move you
        return true;
    }

    player_.setPosition(target);

    switch (level_.tileAt(target)) {
        case Tile::Gem:
            level_.setTile(target, Tile::Floor);
            ++gemsCollected_;
            score_ += 10;
            log("You found a gem! (" + std::to_string(gemsCollected_) + "/" +
                std::to_string(level_.totalGems()) + ")");
            if (gemsCollected_ == level_.totalGems()) {
                log("You hear a rumble... the exit is open!");
            }
            break;
        case Tile::Exit:
            if (gemsCollected_ == level_.totalGems()) {
                state_ = State::LevelComplete;
            } else {
                log("The exit is sealed. Gems left: " +
                    std::to_string(level_.totalGems() - gemsCollected_) + ".");
            }
            break;
        case Tile::Floor:
        case Tile::Wall:
            break;
    }
    return true;
}

void Game::updateEnemies() {
    const TurnInfo info{level_, player_.position(), rng_};

    // Like Unreal calling Tick() on every Actor, once per frame
    for (const std::unique_ptr<Enemy>& enemy : enemies_) {
        if (!enemy->isAlive()) {
            continue;
        }
        // Polymorphism (Chapter 15): bats and trolls each decide in their own way
        const Vec2 target = enemy->position() + enemy->decideMove(info);

        if (target == enemy->position() || !level_.isWalkable(target)) {
            continue;
        }
        if (target == player_.position()) {
            collide(*enemy);
            if (state_ != State::Playing) {
                break;
            }
        } else if (enemyAt(target) == nullptr) {
            enemy->setPosition(target);
        }
    }

    // Remove the enemies that were defeated this turn (C++20 std::erase_if + a lambda)
    std::erase_if(enemies_, [](const std::unique_ptr<Enemy>& e) { return !e->isAlive(); });
}

void Game::collide(Enemy& enemy) {
    player_.takeDamage(enemy.damage());
    enemy.kill();
    log("You clash with a " + enemy.name() + "! It's gone, but you lose " +
        std::to_string(enemy.damage()) + " HP.");

    if (player_.isDead()) {
        state_ = State::Lost;
    }
}

Enemy* Game::enemyAt(Vec2 position) {
    const auto it = std::ranges::find_if(enemies_, [&](const std::unique_ptr<Enemy>& e) {
        return e->isAlive() && e->position() == position;
    });
    return it != enemies_.end() ? it->get() : nullptr;
}

void Game::log(std::string message) {
    messages_.push_back(std::move(message));
}

void Game::render() const {
    // 1. Draw the tiles into a "frame buffer" (a Grid of characters)
    Grid<char> frame(level_.width(), level_.height(), ' ');
    const bool exitOpen = gemsCollected_ == level_.totalGems();
    for (int y = 0; y < level_.height(); ++y) {
        for (int x = 0; x < level_.width(); ++x) {
            frame[{x, y}] = glyphForTile(level_.tileAt({x, y}), exitOpen);
        }
    }

    // 2. Draw the entities on top. Each one knows its own glyph (polymorphism again)
    for (const std::unique_ptr<Enemy>& enemy : enemies_) {
        if (enemy->isAlive()) {
            frame[enemy->position()] = enemy->glyph();
        }
    }
    frame[player_.position()] = player_.glyph();

    // 3. Write the HUD, the map and the messages into a string stream first. The screen is
    //    redrawn on every key press, and one big print is much faster than hundreds of
    //    small ones, so the picture doesn't flicker
    std::ostringstream screen;
    screen << "GEM CRAWLER  |  Level " << levelIndex_ + 1 << "/" << levels_.size() << ": "
           << level_.name() << '\n'
           << "HP [" << std::string(static_cast<std::size_t>(player_.health()), '#')
           << std::string(static_cast<std::size_t>(Player::kMaxHealth - player_.health()), '-')
           << "]   Gems " << gemsCollected_ << "/" << level_.totalGems() << "   Score "
           << score_ << "   Turn " << turn_ << "\n\n";

    for (int y = 0; y < frame.height(); ++y) {
        for (int x = 0; x < frame.width(); ++x) {
            const char c = frame[{x, y}];
            screen << colorFor(c) << c;
        }
        screen << "\x1b[0m\n";
    }

    screen << "\n@ you   $ gem   X sealed exit   E open exit   b bat (1 dmg)   T troll (2 dmg)\n\n";
    for (const std::string& message : messages_) {
        screen << "> " << message << '\n';
    }
    if (state_ == State::Playing) {
        screen << "\nMove with W A S D (no need to press Enter). Q quits. ";
    }

    // 4. Show the finished frame
    console::clear();
    std::cout << screen.str() << std::flush;
}
```

#### Step 8: main.cpp - the entry point

`main` is short, as it should be: it creates the game and runs it. Its main job is to be the last line of defense against errors, catching `LevelError` (a broken level) and any other `std::exception`. It also reads an optional command-line argument: `argc` is the number of arguments and `argv` holds them as C strings (`argv[0]` is the program name). Passing a number fixes the random seed, so the bats move exactly the same way every time, which is very useful for testing and debugging:

__game/src/main.cpp__

```cpp
// Gem Crawler - a small turn-based terminal game.
// Final chapter of the "C and C++ quickstart" tutorial.

#include <exception>
#include <iostream>
#include <random>
#include <string>

#include "Game.h"
#include "Levels.h"

int main(int argc, char* argv[]) {
    try {
        // Optional: pass a number to get the same "random" bats every time (e.g. gem_crawler 42)
        const unsigned int seed = argc > 1 ? static_cast<unsigned int>(std::stoul(argv[1]))
                                           : std::random_device{}();

        Game game(makeLevels(), seed);
        game.run();
    } catch (const LevelError& error) {
        std::cerr << "Broken level: " << error.what() << '\n';
        return 1;
    } catch (const std::exception& error) {
        std::cerr << "Unexpected error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
```

#### Step 9: Building and running the game

__On Windows, with Visual Studio Community (the easiest way):__ The game comes with a `CMakeLists.txt`, and Visual Studio opens CMake projects directly, with no project file to create:

1. Open __Visual Studio Community__ and, on the start window, click __"Open a local folder"__ (if Visual Studio is already open: __File → Open → Folder...__).
2. Select the __game__ folder, the one that contains `CMakeLists.txt`.
3. Wait for Visual Studio to configure the project. The __Output__ window shows "CMake generation finished" when it's done.
4. In the toolbar, open the dropdown next to the green ▶ button (the "startup item") and choose __gem_crawler.exe__.
5. Press __Ctrl + F5__ (Debug → Start Without Debugging). Visual Studio builds the game and opens it in a console window. Click that window and play with `W`, `A`, `S` and `D`.

After changing the code, press Ctrl + F5 again to rebuild and run. Press __F5__ instead to run with the debugger: click the left margin of a line in `Game.cpp` to set a breakpoint, and the game pauses there so you can inspect the variables.

Ps. If Visual Studio doesn't recognize the folder as a CMake project, open the __Visual Studio Installer__, click __Modify__ and check that the __"C++ CMake tools for Windows"__ component is selected (it's part of the "Desktop development with C++" workload).

__From the command line:__ Open a terminal in the `game` folder. With GCC or Clang, compile all the source files at once (C++20 is required):

```bash
g++ -std=c++20 -Wall -Wextra src/*.cpp -o gem_crawler
./gem_crawler          # Linux, macOS, Git Bash
.\gem_crawler.exe      # Windows PowerShell
```

With MSVC, in the Developer PowerShell for VS:

```bash
cl /std:c++20 /EHsc /W4 src\*.cpp /Fe:gem_crawler.exe
.\gem_crawler.exe
```

Or with CMake, using the `CMakeLists.txt` that comes with the game (it works with any compiler, and with the CMake Tools extension in VS Code you can just click "Build"):

__game/CMakeLists.txt__

```cmake
cmake_minimum_required(VERSION 3.20)
project(GemCrawler LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(gem_crawler
    src/main.cpp
    src/Game.cpp
    src/Entity.cpp
    src/Level.cpp
    src/Console.cpp
)

if(MSVC)
    target_compile_options(gem_crawler PRIVATE /W4 /permissive-)
else()
    target_compile_options(gem_crawler PRIVATE -Wall -Wextra -Wpedantic)
endif()
```

```bash
cmake -S . -B build
cmake --build build
```

The executable ends up inside the `build` folder (with Visual Studio's generator, inside `build/Debug`). When you open the folder in Visual Studio, it goes to `out/build/x64-Debug` instead. Try running it from a terminal with a fixed seed, like `gem_crawler 42`, to get the same game every time.

#### Step 10: Sharing your project

When you share a C or C++ project (on GitHub, for example), share the __source code and the build files__ (`CMakeLists.txt`), never the compiled results. Executables and object files are specific to an operating system and a compiler, and anyone can rebuild them. A `.gitignore` file at the root of the repository tells Git which files to leave out:

```
build/
out/
*.exe
*.o
*.obj
*.pdb
.vs/
```

And just like with any project, a README explaining how to build and run it (the commands from Step 9) goes a long way.

#### Step 11: Challenges - make it your own

The best way to consolidate what you've learned is to extend the game. Some ideas, roughly in order of difficulty:

1. __A third level:__ Design it in `Levels.h`. Make it bigger, with more trolls.
2. __Health potions:__ Add a new tile (`+`) that heals 2 HP when collected. You'll touch the `Tile` enum, the level parser, `movePlayer` and the rendering.
3. __A new enemy:__ Create a `Ghost` class that moves through walls, or a `Spider` that only moves vertically. Thanks to polymorphism, `Game` barely needs to change: add a value to `EnemyKind`, a symbol to the parser and a case to `makeEnemy`.
4. __High scores:__ Save the best score to a file with `std::ofstream`, and show it on the title screen (read it with `std::ifstream`).
5. __Levels from files:__ Load the maps from `.txt` files instead of `Levels.h`, and use `std::filesystem` to list all the files in a `levels` folder.
6. __Smarter trolls:__ Replace the greedy chase with a real pathfinding algorithm: a breadth-first search with `std::queue`, or A* with `std::priority_queue`.
7. __Real-time and graphics:__ Port the game to a graphics library like __raylib__ (a C library made for learning game programming) or __SFML__ (C++), with smooth movement instead of turns. The `Game`, `Level` and `Entity` classes can stay almost the same. Only the input and the rendering change.

After that, you're ready for the BONUS section, and for Unreal Engine.

---

### Proposed exercises and answers

Exercises 1 to 8 are in C, and 9 to 15 are in C++. Compile them with warnings enabled (`-Wall -Wextra`), and for the ones that use memory, also try `-fsanitize=address`.

##### 1. Temperature table (C)

Print a conversion table from Celsius to Fahrenheit, from 0 °C to 100 °C in steps of 10. The formula is `F = C * 9 / 5 + 32`.

**Tip**: Use a `for` loop, and watch out for integer division if you want decimals in the result (Chapter 4).

##### 2. FizzBuzz (C)

Print the numbers from 1 to 30, but print "Fizz" instead of multiples of 3, "Buzz" instead of multiples of 5, and "FizzBuzz" instead of numbers that are multiples of both.

**Tip**: The `%` operator tells you if a number is a multiple of another. Think about the order of your `if` checks.

##### 3. Prime numbers (C)

Write a function `bool isPrime(int n)` and use it to print all the prime numbers below 50.

**Tip**: A number is prime if it's greater than 1 and has no divisors between 2 and its square root. Checking `i * i <= n` avoids calling `sqrt`.

##### 4. Sum of digits with recursion (C)

Write a __recursive__ function `int sumDigits(int n)` that returns the sum of the digits of a non-negative number. For example, `sumDigits(1234)` returns `10`.

**Tip**: `n % 10` is the last digit and `n / 10` is the number without it. What's the base case?

##### 5. Reversing a string in place (C)

Write a function `void reverse(char *text)` that reverses a string in place (without creating another string), using pointers. Test it with "Unreal".

**Tip**: Use one pointer at the first character and another at the last one (found with `strlen`), swap the characters they point to, and move them toward the middle (Chapter 7).

##### 6. Dynamic array (C)

Read a number `n` from the user, allocate an array of `n` integers on the heap, fill it with the squares of 1 to `n`, print the values and their sum, and free the memory. Handle invalid input and allocation failures.

**Tip**: Use `malloc` and `free` (Chapter 8). Remember to check what `scanf` and `malloc` return.

##### 7. The most valuable item (C)

Create an `enum` called `Rarity` (common, rare, epic) and a `struct Item` with a name, a rarity and a value. Fill an array with 5 items, and write a function that returns a __pointer__ to the most valuable one. Print its name, rarity and value.

**Tip**: The function can receive `const Item *items` and a count. Use a `switch` to convert the rarity to text (Chapter 9).

##### 8. Applying a function to an array (C)

Write a function `void applyToAll(int *values, size_t count, int (*operation)(int))` that replaces each element with the result of `operation`. Then write `doubleIt`, `square` and `negate`, and apply them to the array `{1, 2, 3, 4, 5}` one after the other, printing the array after each step.

**Tip**: Review the function pointers in Chapter 11.

##### 9. An ability cooldown (C++)

Games limit how often abilities can be used with __cooldowns__. Create a class `Cooldown` constructed with a duration in seconds, with the methods `bool tryUse()` (returns `true` and starts the cooldown if it's ready, `false` otherwise), `void update(float deltaTime)` (advances time) and `bool isReady() const`. Simulate a few frames to test it.

**Tip**: Store the remaining time as a private member and make sure it never goes below zero (Chapters 13 and 14).

##### 10. Shapes and polymorphism (C++)

Create an abstract class `Shape` with the pure virtual methods `double area() const` and `std::string name() const`. Derive `Circle`, `Rectangle` and `Triangle` from it. Store several shapes in a `std::vector<std::unique_ptr<Shape>>`, print the name and area of each one, and then the total area.

**Tip**: Don't forget the virtual destructor (Chapters 15 and 18).

##### 11. Summing anything (C++)

Write a function template `T sumAll(const std::vector<T>& values)` that returns the sum of all elements. Then create a `struct Money` (holding an amount in cents) with `operator+` and `operator<<`, and test `sumAll` with a vector of `int`, a vector of `double` and a vector of `Money`.

**Tip**: Start the sum with `T{}`, the "zero" value of any type (Chapter 16).

##### 12. Word frequency (C++)

Given the sentence `"the troll saw the gem and the bat saw the troll"`, count how many times each word appears using a `std::map<std::string, int>`, and print the words that appear more than once.

**Tip**: `std::istringstream` (from `<sstream>`) lets you read words from a string with `>>`, just like `std::cin` (Chapter 17).

##### 13. Cleaning up a leaderboard (C++)

Given `std::vector<int> scores = {320, -5, 990, 540, -1, 75, 810};` (the negative values are corrupted entries), remove the negative values, sort the scores from highest to lowest, print the top 3 and the average of all valid scores.

**Tip**: Use `std::erase_if`, `std::sort` with a lambda (or `std::greater`) and `std::accumulate` (Chapter 20).

##### 14. Validating input (C++)

Write a function `int parseAge(const std::string& text)` that converts the text to a number and throws `std::invalid_argument` if it's not a number, or `std::out_of_range` if it's not between 0 and 150. Test it with `"42"`, `"abc"` and `"200"` inside `try`/`catch` blocks. Then write a second version, `std::optional<int> tryParseAge(const std::string& text)`, that returns an empty optional instead of throwing.

**Tip**: `std::stoi` already throws `std::invalid_argument` for text that isn't a number (Chapters 21 and 22).

##### 15. Copy or move? (C++)

Predict the output of the program below before running it, and explain each line:

```cpp
#include <iostream>
#include <utility>
#include <vector>

struct Tracker {
    Tracker() { std::cout << "default\n"; }
    Tracker(const Tracker&) { std::cout << "copy\n"; }
    Tracker(Tracker&&) noexcept { std::cout << "move\n"; }
};

int main() {
    std::vector<Tracker> trackers;
    trackers.reserve(3);
    Tracker original;
    trackers.push_back(original);
    trackers.push_back(std::move(original));
    trackers.emplace_back();
}
```

**Tip**: Review Chapter 19. Why does the program call `reserve(3)` first?

#### Answers (Try to solve yourself before checking these solutions)

```c
// 1. Temperature table
#include <stdio.h>

int main(void) {
    printf("Celsius  Fahrenheit\n");
    for (int celsius = 0; celsius <= 100; celsius += 10) {
        double fahrenheit = celsius * 9.0 / 5.0 + 32.0;   // 9.0 avoids integer division
        printf("%7d  %10.1f\n", celsius, fahrenheit);
    }
    return 0;
}
```

```c
// 2. FizzBuzz
#include <stdio.h>

int main(void) {
    for (int i = 1; i <= 30; i++) {
        if (i % 15 == 0) {            // multiple of both 3 and 5: must be checked first!
            printf("FizzBuzz\n");
        } else if (i % 3 == 0) {
            printf("Fizz\n");
        } else if (i % 5 == 0) {
            printf("Buzz\n");
        } else {
            printf("%d\n", i);
        }
    }
    return 0;
}
```

```c
// 3. Prime numbers
#include <stdbool.h>
#include <stdio.h>

bool isPrime(int n) {
    if (n < 2) {
        return false;
    }
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            return false;             // found a divisor: not prime
        }
    }
    return true;
}

int main(void) {
    for (int n = 2; n < 50; n++) {
        if (isPrime(n)) {
            printf("%d ", n);
        }
    }
    printf("\n");
    return 0;
}
```

```c
// 4. Sum of digits with recursion
#include <stdio.h>

int sumDigits(int n) {
    if (n < 10) {
        return n;                          // base case: a single digit
    }
    return n % 10 + sumDigits(n / 10);     // last digit + sum of the others
}

int main(void) {
    printf("%d\n", sumDigits(1234));       // 10
    printf("%d\n", sumDigits(9));          // 9
    printf("%d\n", sumDigits(90817));      // 25
    return 0;
}
```

```c
// 5. Reversing a string in place
#include <stdio.h>
#include <string.h>

void reverse(char *text) {
    size_t length = strlen(text);
    if (length < 2) {
        return;
    }
    char *left = text;
    char *right = text + length - 1;
    while (left < right) {
        char temp = *left;
        *left = *right;
        *right = temp;
        left++;
        right--;
    }
}

int main(void) {
    char word[] = "Unreal";      // an array (modifiable), not a pointer to a literal
    reverse(word);
    printf("%s\n", word);        // laernU
    return 0;
}
```

```c
// 6. Dynamic array
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n = 0;
    printf("How many squares? ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Please type a positive number.\n");
        return 1;
    }

    long long *squares = malloc((size_t)n * sizeof *squares);
    if (squares == NULL) {
        printf("Not enough memory.\n");
        return 1;
    }

    long long sum = 0;
    for (int i = 0; i < n; i++) {
        squares[i] = (long long)(i + 1) * (i + 1);
        sum += squares[i];
        printf("%lld ", squares[i]);
    }
    printf("\nSum: %lld\n", sum);

    free(squares);
    return 0;
}
```

```c
// 7. The most valuable item
#include <stdio.h>

typedef enum { RARITY_COMMON, RARITY_RARE, RARITY_EPIC } Rarity;

typedef struct {
    const char *name;
    Rarity rarity;
    int value;
} Item;

const char *rarityName(Rarity rarity) {
    switch (rarity) {
        case RARITY_COMMON: return "common";
        case RARITY_RARE:   return "rare";
        case RARITY_EPIC:   return "epic";
    }
    return "unknown";
}

const Item *mostValuable(const Item *items, size_t count) {
    if (count == 0) {
        return NULL;
    }
    const Item *best = &items[0];
    for (size_t i = 1; i < count; i++) {
        if (items[i].value > best->value) {
            best = &items[i];
        }
    }
    return best;
}

int main(void) {
    Item loot[] = {
        {"Rusty Sword", RARITY_COMMON, 5},
        {"Silver Ring", RARITY_RARE, 120},
        {"Dragon Scale", RARITY_EPIC, 300},
        {"Bread", RARITY_COMMON, 1},
        {"Magic Map", RARITY_RARE, 90},
    };
    const Item *best = mostValuable(loot, sizeof(loot) / sizeof(loot[0]));
    if (best != NULL) {
        printf("%s (%s) worth %d\n", best->name, rarityName(best->rarity), best->value);
    }
    return 0;
}
```

```c
// 8. Applying a function to an array
#include <stdio.h>

int doubleIt(int x) { return x * 2; }
int square(int x)   { return x * x; }
int negate(int x)   { return -x; }

void applyToAll(int *values, size_t count, int (*operation)(int)) {
    for (size_t i = 0; i < count; i++) {
        values[i] = operation(values[i]);
    }
}

void printArray(const int *values, size_t count) {
    for (size_t i = 0; i < count; i++) {
        printf("%d ", values[i]);
    }
    printf("\n");
}

int main(void) {
    int values[] = {1, 2, 3, 4, 5};
    size_t count = sizeof(values) / sizeof(values[0]);

    int (*steps[])(int) = {doubleIt, square, negate};   // an array of function pointers
    for (size_t i = 0; i < 3; i++) {
        applyToAll(values, count, steps[i]);
        printArray(values, count);
    }
    return 0;
}
```

```cpp
// 9. An ability cooldown
#include <algorithm>
#include <iostream>

class Cooldown {
public:
    explicit Cooldown(float duration) : duration_(duration) {}

    bool tryUse() {
        if (!isReady()) {
            return false;
        }
        remaining_ = duration_;
        return true;
    }

    void update(float deltaTime) { remaining_ = std::max(0.0f, remaining_ - deltaTime); }
    bool isReady() const { return remaining_ <= 0.0f; }
    float remaining() const { return remaining_; }

private:
    float duration_;
    float remaining_ = 0.0f;
};

int main() {
    Cooldown fireball(1.5f);
    const float deltaTime = 0.5f;          // pretend each frame takes half a second

    for (int frame = 1; frame <= 6; frame++) {
        bool cast = fireball.tryUse();
        std::cout << "Frame " << frame << ": " << (cast ? "FIREBALL!" : "cooling down...")
                  << " (remaining " << fireball.remaining() << "s)\n";
        fireball.update(deltaTime);
    }
}
```

```cpp
// 10. Shapes and polymorphism
#include <iostream>
#include <memory>
#include <numbers>
#include <string>
#include <vector>

class Shape {
public:
    virtual ~Shape() = default;
    virtual double area() const = 0;
    virtual std::string name() const = 0;
};

class Circle : public Shape {
public:
    explicit Circle(double radius) : radius_(radius) {}
    double area() const override { return std::numbers::pi * radius_ * radius_; }  // C++20
    std::string name() const override { return "Circle"; }

private:
    double radius_;
};

class Rectangle : public Shape {
public:
    Rectangle(double width, double height) : width_(width), height_(height) {}
    double area() const override { return width_ * height_; }
    std::string name() const override { return "Rectangle"; }

private:
    double width_, height_;
};

class Triangle : public Shape {
public:
    Triangle(double base, double height) : base_(base), height_(height) {}
    double area() const override { return base_ * height_ / 2.0; }
    std::string name() const override { return "Triangle"; }

private:
    double base_, height_;
};

int main() {
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Circle>(1.0));
    shapes.push_back(std::make_unique<Rectangle>(3.0, 4.0));
    shapes.push_back(std::make_unique<Triangle>(6.0, 2.0));

    double total = 0.0;
    for (const auto& shape : shapes) {
        std::cout << shape->name() << ": " << shape->area() << '\n';
        total += shape->area();
    }
    std::cout << "Total area: " << total << '\n';
}
```

```cpp
// 11. Summing anything
#include <iostream>
#include <vector>

template <typename T>
T sumAll(const std::vector<T>& values) {
    T total{};                          // the "zero" of T: 0, 0.0, Money{0}...
    for (const T& value : values) {
        total = total + value;
    }
    return total;
}

struct Money {
    long long cents = 0;
    Money operator+(const Money& other) const { return {cents + other.cents}; }
};

std::ostream& operator<<(std::ostream& out, const Money& money) {
    return out << '$' << money.cents / 100 << '.' << (money.cents % 100 < 10 ? "0" : "")
               << money.cents % 100;
}

int main() {
    std::cout << sumAll(std::vector<int>{1, 2, 3, 4}) << '\n';          // 10
    std::cout << sumAll(std::vector<double>{0.5, 0.25, 1.0}) << '\n';   // 1.75
    std::cout << sumAll(std::vector<Money>{{199}, {1050}, {5}}) << '\n'; // $12.54
}
```

```cpp
// 12. Word frequency
#include <iostream>
#include <map>
#include <sstream>
#include <string>

int main() {
    std::string sentence = "the troll saw the gem and the bat saw the troll";
    std::istringstream stream(sentence);
    std::map<std::string, int> counts;

    std::string word;
    while (stream >> word) {            // reads one word at a time
        counts[word]++;
    }

    for (const auto& [text, count] : counts) {
        if (count > 1) {
            std::cout << text << ": " << count << '\n';
        }
    }
}
```

```cpp
// 13. Cleaning up a leaderboard
#include <algorithm>
#include <functional>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::vector<int> scores = {320, -5, 990, 540, -1, 75, 810};

    std::erase_if(scores, [](int score) { return score < 0; });
    std::sort(scores.begin(), scores.end(), std::greater<int>());

    std::cout << "Top 3:";
    for (std::size_t i = 0; i < 3 && i < scores.size(); i++) {
        std::cout << ' ' << scores[i];
    }

    double average = std::accumulate(scores.begin(), scores.end(), 0.0) /
                     static_cast<double>(scores.size());
    std::cout << "\nAverage: " << average << '\n';
}
```

```cpp
// 14. Validating input
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>

int parseAge(const std::string& text) {
    std::size_t used = 0;
    int age = std::stoi(text, &used);         // throws std::invalid_argument if not a number
    if (used != text.size()) {
        throw std::invalid_argument("extra characters after the number");
    }
    if (age < 0 || age > 150) {
        throw std::out_of_range("age must be between 0 and 150");
    }
    return age;
}

std::optional<int> tryParseAge(const std::string& text) {
    try {
        return parseAge(text);
    } catch (const std::exception&) {
        return std::nullopt;
    }
}

int main() {
    for (const std::string text : {"42", "abc", "200"}) {
        try {
            int age = parseAge(text);         // parse first: if it throws, nothing is printed
            std::cout << "Age: " << age << '\n';
        } catch (const std::out_of_range& error) {
            std::cout << "Out of range: " << error.what() << '\n';
        } catch (const std::invalid_argument& error) {
            std::cout << "Not a number: '" << text << "' (" << error.what() << ")\n";
        }
    }

    std::cout << tryParseAge("30").value_or(-1) << ' ' << tryParseAge("x").value_or(-1) << '\n';
}
```

```cpp
// 15. Copy or move?
#include <iostream>
#include <utility>
#include <vector>

struct Tracker {
    Tracker() { std::cout << "default\n"; }
    Tracker(const Tracker&) { std::cout << "copy\n"; }
    Tracker(Tracker&&) noexcept { std::cout << "move\n"; }
};

int main() {
    std::vector<Tracker> trackers;
    trackers.reserve(3);                       // room for 3: no reallocations below
    Tracker original;                          // "default": a normal object is created
    trackers.push_back(original);              // "copy": original is an lvalue, it must stay intact
    trackers.push_back(std::move(original));   // "move": std::move says we're done with it
    trackers.emplace_back();                   // "default": built directly inside the vector
}
// Without reserve(3), the vector would grow while we add elements, and you'd see extra
// "move" lines as it transfers the existing elements to a bigger block of memory
// (moves, and not copies, because the move constructor is noexcept).
```

---

### BONUS - From here to Unreal Engine

If you've made it this far, you know more C++ than you need to start writing gameplay code in Unreal Engine. Unreal C++ is still C++, but the engine adds its own conventions, macros and systems on top of it. This section is a map of what's waiting for you, connecting it to what you've learned.

1. __Installing Unreal Engine__

a. Download the __Epic Games Launcher__ from __unrealengine.com__, sign in, open the __Unreal Engine__ tab and install an engine version from the __Library__ section.

b. On __Windows__, install __Visual Studio__ (Chapter 2) with the workloads __"Game development with C++"__ and __"Desktop development with C++"__. Unreal's documentation page "Setting Up Visual Studio" lists the exact version and components each engine release expects. JetBrains __Rider__ is a popular alternative with excellent Unreal support.

c. On __macOS__, install __Xcode__ from the App Store. On __Linux__, Epic provides pre-built engine binaries, and you can also build the engine from source.

Ps. Unreal's full C++ source code is available on GitHub, once you link your GitHub account to your Epic Games account. Reading engine code is a great way to learn, and with everything from this tutorial, you'll be able to follow it.

2. __Creating your first C++ project__

In the Unreal Project Browser, choose the __Games__ category and a template (__Blank__ or __Third Person__ are good starts), select __C++__ instead of Blueprint as the project type, give it a name and click __Create__. Unreal generates the project and its Visual Studio (or Xcode) solution. To add a class later, use __Tools → New C++ Class__ in the editor, and pick a parent class (like `Actor` or `Character`).

A C++ project looks like this:

```
MyGame/
├── MyGame.uproject          the project file (open it to launch the editor)
├── Config/                  settings (.ini files)
├── Content/                 assets: meshes, textures, maps, Blueprints
└── Source/
    ├── MyGame.Target.cs     build targets (Unreal Build Tool, Chapter 10)
    └── MyGame/
        ├── MyGame.Build.cs  the module's dependencies
        ├── GemPickup.h      your classes: a header...
        └── GemPickup.cpp    ...and a source file, just like in Chapter 10
```

3. __Unreal's naming conventions__

Unreal uses prefixes to tell you what kind of type you're looking at, plus PascalCase for everything (types, functions and variables):

| Prefix | Meaning | Examples |
|---|---|---|
| `A` | Classes derived from `AActor` (things placed in the world) | `AActor`, `ACharacter`, `AGemPickup` |
| `U` | Classes derived from `UObject` (including components) | `UObject`, `UStaticMeshComponent` |
| `F` | Structs and other plain classes | `FVector`, `FString`, `FHitResult` |
| `E` | Enums | `ECollisionChannel` |
| `T` | Templates | `TArray`, `TMap`, `TObjectPtr`, `TSubclassOf` |
| `I` | Interfaces | `IInteractable` |
| `b` | Boolean variables | `bIsDead`, `bCanEverTick` |

Unreal also uses its own fixed-width integers (`int32`, `uint8`, `int64`), `float` and `double` for decimals (positions in Unreal Engine 5 use `double`), and the `TEXT("...")` macro around string literals, so they use the engine's character type on every platform.

4. __The reflection system: UCLASS, UPROPERTY and UFUNCTION__

Standard C++ can't list a class's members while the program runs, but the Unreal Editor needs exactly that: to show your variables in the Details panel, to save them, to expose them to Blueprints and to let the garbage collector find your pointers. Unreal solves this with macros that mark what should be "visible" to the engine. Before compiling, the __Unreal Header Tool__ reads them and generates extra code (the `.generated.h` files):

| Macro | Placed on | What it does |
|---|---|---|
| `UCLASS()` | A class | Registers the class with the engine |
| `GENERATED_BODY()` | Inside the class | Where the generated code is inserted |
| `UPROPERTY(...)` | A member variable | Exposes it to the editor, Blueprints, saving and the garbage collector |
| `UFUNCTION(...)` | A member function | Exposes it to Blueprints, delegates, networking and more |
| `USTRUCT()` / `UENUM()` | A struct / an enum | Makes them usable as properties and in Blueprints |

Common specifiers include `EditAnywhere` (editable in the Details panel), `VisibleAnywhere` (visible, but read-only), `BlueprintReadOnly` / `BlueprintReadWrite` (accessible from Blueprints) and `BlueprintCallable` (a function that Blueprints can call).

5. __Your first actor: a spinning gem__

Here is the gem from our game, as a real Unreal actor: it spins every frame, and disappears when the player touches it. Read it slowly: almost every line uses something from this tutorial. (This code needs a project named "MyGame", since the `MYGAME_API` macro comes from the module's name.)

```cpp
// GemPickup.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GemPickup.generated.h"   // generated by the Unreal Header Tool: must be the last include

class UStaticMeshComponent;        // forward declaration: we only use a pointer here

UCLASS()
class MYGAME_API AGemPickup : public AActor   // inheritance (Chapter 15): a gem "is an" Actor
{
    GENERATED_BODY()

public:
    AGemPickup();                                     // constructor: default values
    virtual void Tick(float DeltaTime) override;      // called every frame

protected:
    virtual void BeginPlay() override;                // called when the game starts

    UFUNCTION()        // functions bound to dynamic delegates must be UFUNCTIONs
    void OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                   UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
                   bool bFromSweep, const FHitResult& SweepResult);

    UPROPERTY(VisibleAnywhere, Category = "Gem")
    TObjectPtr<UStaticMeshComponent> Mesh;            // composition: the gem HAS a mesh

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Gem")
    float RotationSpeed = 90.0f;                      // degrees per second

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Gem")
    int32 Points = 10;
};
```

```cpp
// GemPickup.cpp
#include "GemPickup.h"

#include "Components/StaticMeshComponent.h"
#include "GameFramework/Pawn.h"

AGemPickup::AGemPickup()
{
    PrimaryActorTick.bCanEverTick = true;    // we want Tick() to run every frame

    // Components are created in the constructor, with a template function (Chapter 16)
    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    SetRootComponent(Mesh);
    Mesh->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
    Mesh->SetGenerateOverlapEvents(true);
}

void AGemPickup::BeginPlay()
{
    Super::BeginPlay();                      // always call the parent's version first

    // A delegate: a type-safe callback (Chapters 11 and 20)
    Mesh->OnComponentBeginOverlap.AddDynamic(this, &AGemPickup::OnOverlap);
}

void AGemPickup::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // DeltaTime is the time since the last frame, so the speed doesn't depend on the frame rate
    AddActorLocalRotation(FRotator(0.0f, RotationSpeed * DeltaTime, 0.0f));
}

void AGemPickup::OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                           UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
                           bool bFromSweep, const FHitResult& SweepResult)
{
    if (OtherActor != nullptr && OtherActor->IsA<APawn>())   // check pointers (Chapter 7)
    {
        UE_LOG(LogTemp, Log, TEXT("%s collected a gem worth %d points!"),
               *OtherActor->GetName(), Points);
        Destroy();                           // the engine removes and later frees the actor
    }
}
```

Build the project, drag a `GemPickup` from the Content Browser into the level, choose a mesh for it in the Details panel (like a sphere or a cube), and press Play. Notice the brace style: Unreal's coding standard puts braces on their own lines. While the editor is open, you can recompile your C++ changes with __Live Coding__ (`Ctrl + Alt + F11` on Windows), without restarting it.

6. __Everything you learned, in Unreal__

| What you learned | Chapter | How it shows up in Unreal |
|---|---|---|
| The game loop | 5, 23 | The engine runs the loop, and calls your `Tick(float DeltaTime)` every frame |
| Fixed-width integers, bit flags | 4 | `int32`, `uint8`, collision channels |
| Pointers and null checks | 7 | Actors and components are always used through pointers: `if (IsValid(Target))` |
| Structs and enums | 9 | `USTRUCT()` structs with an `F` prefix, `UENUM()` enums with an `E` prefix |
| Headers, macros, build systems | 10 | `.h`/`.cpp` per class, `UCLASS()` and friends, `.Build.cs` modules |
| Callbacks and function pointers | 11 | Delegates: `OnComponentBeginOverlap.AddDynamic(...)`, timers |
| References and `const` | 12 | `const FVector& Location` parameters everywhere |
| Classes, constructors | 13, 14 | Defaults in the constructor, gameplay setup in `BeginPlay()` |
| Inheritance and virtual functions | 15 | `AActor` → `APawn` → `ACharacter`, overriding `BeginPlay()` and `Tick()`, `Super::` |
| Operator overloading and templates | 16 | `FVector` math, `TArray<T>`, `Cast<T>()`, `CreateDefaultSubobject<T>()` |
| The STL | 17 | `TArray`, `TMap`, `TSet`, `FString` |
| RAII and smart pointers | 18 | Garbage-collected `UObject`s with `UPROPERTY()`, plus `TUniquePtr` / `TSharedPtr` |
| Move semantics | 19 | `MoveTemp()` |
| Lambdas and algorithms | 20 | `TArray::Sort`, `FindByPredicate`, `RemoveAll`, lambdas bound to delegates |
| Error handling | 21 | `check()`, `ensure()` and `UE_LOG` instead of exceptions |
| Modern C++ | 22 | C++20 by default, with engine equivalents like `TOptional` |

7. __Where to go next__

* Build tiny things first: a door that opens when the player gets close, a health component, a spawner that creates enemies with `SpawnActor`, a pickup that gives points. Small projects teach more than big unfinished ones.
* Learn how C++ and Blueprints work together: write the core logic in C++, expose it with `UFUNCTION(BlueprintCallable)` and `UPROPERTY(EditAnywhere)`, and let Blueprints handle the details that change often.
* When something crashes, use the debugger (Chapter 2) and read the call stack. Most crashes in Unreal C++ are null pointers (Chapter 7).

Useful resources:

* __Unreal Engine documentation__ (__dev.epicgames.com/documentation__): start with the "Programming with C++" section.
* __Epic Developer Community__ (__dev.epicgames.com/community__): free courses and tutorials from Epic and the community.
* __learncpp.com__: a free, thorough and up-to-date C++ tutorial, to deepen everything you saw here.
* __cppreference.com__: the reference for the C and C++ languages and standard libraries.
* __C++ Core Guidelines__ (__isocpp.github.io/CppCoreGuidelines__): best practices from the creators of the language.
* __Game Programming Patterns__ (__gameprogrammingpatterns.com__): a free book about the architecture of games (game loops, components, state machines...).
* Books: *The C Programming Language* (Kernighan and Ritchie), *A Tour of C++* (Bjarne Stroustrup) and *Effective Modern C++* (Scott Meyers).

Furthermore, remember that both languages and Unreal Engine keep evolving: new standards, new engine versions, new tools. The fundamentals you learned here (memory, ownership, classes, polymorphism, the game loop) don't change, and they're what makes learning everything else easy. Have fun building games!
