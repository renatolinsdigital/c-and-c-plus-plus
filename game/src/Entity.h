#pragma once

#include <random>
#include <string>

#include "Level.h"
#include "Vec2.h"

// Everything that lives on the map and is not a tile.
// It plays the role of Unreal's AActor: it has a position and can be drawn.
class Entity {
public:
    explicit Entity(Vec2 position) : position_(position) {}
    virtual ~Entity() = default;  // polymorphic base classes need a virtual destructor

    Vec2 position() const { return position_; }
    void setPosition(Vec2 position) { position_ = position; }

    virtual char glyph() const = 0;        // the character used to draw it
    virtual std::string name() const = 0;  // used in messages

protected:
    Vec2 position_;
};

class Player : public Entity {
public:
    static constexpr int kMaxHealth = 5;

    explicit Player(Vec2 position = {}) : Entity(position) {}

    char glyph() const override { return '@'; }
    std::string name() const override { return "you"; }

    int health() const { return health_; }
    bool isDead() const { return health_ <= 0; }
    void takeDamage(int amount);
    void heal(int amount);

private:
    int health_ = kMaxHealth;  // encapsulated: only takeDamage() can lower it
};

// Everything an enemy may look at when deciding what to do this turn
struct TurnInfo {
    const Level& level;
    Vec2 playerPosition;
    std::mt19937& rng;
};

// Base class for every AI-controlled creature (like an AI-controlled Pawn in Unreal)
class Enemy : public Entity {
public:
    using Entity::Entity;  // inherit Entity's constructor

    bool isAlive() const { return alive_; }
    void kill() { alive_ = false; }

    virtual int damage() const = 0;
    // Returns the direction the enemy wants to move this turn (Dir::None to stay)
    virtual Vec2 decideMove(const TurnInfo& info) = 0;

private:
    bool alive_ = true;
};

// Bats flutter around at random
class Bat : public Enemy {
public:
    using Enemy::Enemy;

    char glyph() const override { return 'b'; }
    std::string name() const override { return "bat"; }
    int damage() const override { return 1; }
    Vec2 decideMove(const TurnInfo& info) override;
};

// Trolls are slow (they move every other turn) but chase you when they see you
class Troll : public Enemy {
public:
    using Enemy::Enemy;

    char glyph() const override { return 'T'; }
    std::string name() const override { return "troll"; }
    int damage() const override { return 2; }
    Vec2 decideMove(const TurnInfo& info) override;

private:
    static constexpr int kSightRange = 8;
    bool resting_ = false;
};
