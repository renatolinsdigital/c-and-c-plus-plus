#pragma once

// Small platform-specific helpers for the terminal (Chapter 10: header + source file)
namespace console {

// Turns on support for ANSI escape codes (colors, clearing the screen).
// Only needed on Windows; on Linux and macOS terminals support them already.
void enableAnsiCodes();

// Clears the terminal and moves the cursor to the top-left corner
void clear();

}  // namespace console
