// Gem Crawler - a small turn-based terminal game.
// Final chapter of the "C and C++ quickstart" tutorial.

#include <exception>
#include <iostream>
#include <random>
#include <string>

#include "Game.h"
#include "Levels.h"

int main(int argc, char* argv[]) {
    try {
        // Optional: pass a number to get the same "random" bats every time (e.g. gem_crawler 42)
        const unsigned int seed = argc > 1 ? static_cast<unsigned int>(std::stoul(argv[1]))
                                           : std::random_device{}();

        Game game(makeLevels(), seed);
        game.run();
    } catch (const LevelError& error) {
        std::cerr << "Broken level: " << error.what() << '\n';
        return 1;
    } catch (const std::exception& error) {
        std::cerr << "Unexpected error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
