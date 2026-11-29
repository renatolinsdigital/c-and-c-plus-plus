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
    void processCommands(const std::string& line);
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
    std::vector<std::string> messages_;  // what happened since the last command
};
