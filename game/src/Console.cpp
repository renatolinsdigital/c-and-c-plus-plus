#include "Console.h"

#include <iostream>

// Conditional compilation (Chapter 10): this block only exists when building on Windows
#ifdef _WIN32
    #define WIN32_LEAN_AND_MEAN  // skip the rarely used parts of windows.h
    #define NOMINMAX             // stop windows.h from defining min and max macros
    #include <windows.h>
#endif

namespace console {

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

}  // namespace console
