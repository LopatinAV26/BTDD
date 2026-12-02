#include "Game.h"
#include <cstdlib>

int main() {
    sf::ContextSettings settings;
    settings.antiAliasingLevel = 8;
    
    Game game(settings);
    game.run();
    
    return EXIT_SUCCESS;
}
