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
