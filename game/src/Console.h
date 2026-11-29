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
