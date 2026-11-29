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
