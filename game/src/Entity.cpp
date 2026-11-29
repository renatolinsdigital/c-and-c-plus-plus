#include "Entity.h"

#include <algorithm>
#include <iterator>
#include <limits>
#include <vector>

// Both functions keep health between 0 and kMaxHealth (Chapter 14: encapsulation)
void Player::takeDamage(int amount) {
    health_ = std::max(0, health_ - amount);
}

void Player::heal(int amount) {
    health_ = std::min(kMaxHealth, health_ + amount);
}

Vec2 Bat::decideMove(const TurnInfo& info) {
    // Keep only the directions that don't lead into a wall (Chapter 20: algorithms + lambdas)
    std::vector<Vec2> options;
    std::ranges::copy_if(Dir::All, std::back_inserter(options),
                         [&](Vec2 d) { return info.level.isWalkable(position_ + d); });

    if (options.empty()) {
        return Dir::None;
    }

    // ...and pick one of them at random
    std::uniform_int_distribution<std::size_t> pick(0, options.size() - 1);
    return options[pick(info.rng)];
}

Vec2 Troll::decideMove(const TurnInfo& info) {
    resting_ = !resting_;  // move, rest, move, rest...
    const int distance = manhattanDistance(position_, info.playerPosition);
    if (resting_ || distance > kSightRange) {
        return Dir::None;
    }

    // Score each direction by how close it would take us to the player.
    // Walls get the worst possible score, so they are never chosen.
    auto distanceAfter = [&](Vec2 d) {
        const Vec2 next = position_ + d;
        return info.level.isWalkable(next) ? manhattanDistance(next, info.playerPosition)
                                           : std::numeric_limits<int>::max();
    };

    // std::ranges::min_element with a "projection": compare directions by distanceAfter(d)
    const Vec2 best = *std::ranges::min_element(Dir::All, {}, distanceAfter);
    return distanceAfter(best) < distance ? best : Dir::None;
}
