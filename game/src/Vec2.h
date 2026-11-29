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
