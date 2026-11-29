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
