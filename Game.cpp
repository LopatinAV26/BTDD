#include "Game.h"

Game::Game(sf::ContextSettings settings)
    : window(sf::VideoMode({windowWidth, windowHeight}), "Battle Toads & Double Dragon",
             sf::Style::Default, sf::State::Windowed, settings) {
    //window.setFramerateLimit(60);
}
////////////////////////////////////////////
void Game::run(int minimumFramePerSeconds) {
    sf::Time timeSinceLastUpdate;
    sf::Time timePerFrame = sf::seconds(1.f / minimumFramePerSeconds);

    while (window.isOpen()) {
        processEvents();
        if (!window.isOpen())
            break;
        timeSinceLastUpdate = clock.restart();

        while (timeSinceLastUpdate > timePerFrame) {
            timeSinceLastUpdate -= timePerFrame;
            update(timePerFrame);
        }
        update(timeSinceLastUpdate);
        render();
    }
}
//Обработка событий---------
void Game::processEvents() {
    while (const auto event = window.pollEvent()) {
        const auto* key = event->getIf<sf::Event::KeyPressed>();
        if (event->is<sf::Event::Closed>() || (key && key->code == sf::Keyboard::Key::Escape)) {
            window.close();
            return;
        }
    }
    world->processInput();
}
////////////////////////////////////////
void Game::update(sf::Time deltaTime) {
    world->update(deltaTime);
    debugInfo->Update(deltaTime, window);
}
///////////////////////
void Game::render() {
    //window.setView(world->view);
    window.setView(debugInfo->debugView);
    window.clear();
    window.draw(*world);
    window.draw(*debugInfo);
    window.display();
}

