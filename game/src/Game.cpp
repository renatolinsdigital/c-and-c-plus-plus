#include "Game.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <optional>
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

        std::string line;
        if (!std::getline(std::cin, line)) {  // input was closed (Ctrl+D / Ctrl+Z)
            state_ = State::Quit;
            break;
        }
        messages_.clear();
        processCommands(line);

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

void Game::processCommands(const std::string& line) {
    // Several keys can be typed at once: "ddds" moves right 3 times, then down
    for (const char key : line) {
        if (state_ != State::Playing) {
            return;
        }
        if (key == 'q' || key == 'Q') {
            state_ = State::Quit;
            return;
        }

        const std::optional<Vec2> direction = directionForKey(key);
        if (!direction) {
            if (!std::isspace(static_cast<unsigned char>(key))) {
                log(std::string("Unknown key '") + key + "'. Use w, a, s, d or q.");
            }
            continue;
        }

        if (movePlayer(*direction)) {
            ++turn_;
            if (state_ == State::Playing) {
                updateEnemies();
            }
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

    // 3. Print the HUD, the map and the messages
    console::clear();
    std::cout << "GEM CRAWLER  |  Level " << levelIndex_ + 1 << "/" << levels_.size() << ": "
              << level_.name() << '\n'
              << "HP [" << std::string(static_cast<std::size_t>(player_.health()), '#')
              << std::string(static_cast<std::size_t>(Player::kMaxHealth - player_.health()), '-')
              << "]   Gems " << gemsCollected_ << "/" << level_.totalGems() << "   Score "
              << score_ << "   Turn " << turn_ << "\n\n";

    for (int y = 0; y < frame.height(); ++y) {
        for (int x = 0; x < frame.width(); ++x) {
            const char c = frame[{x, y}];
            std::cout << colorFor(c) << c;
        }
        std::cout << "\x1b[0m\n";
    }

    std::cout << "\n@ you   $ gem   X sealed exit   E open exit   b bat (1 dmg)   T troll (2 dmg)\n\n";
    for (const std::string& message : messages_) {
        std::cout << "> " << message << '\n';
    }
    if (state_ == State::Playing) {
        std::cout << "\nMove with w/a/s/d (you can chain keys, like \"ddw\"), q to quit. Then press Enter: "
                  << std::flush;
    }
}
