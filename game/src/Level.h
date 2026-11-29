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
