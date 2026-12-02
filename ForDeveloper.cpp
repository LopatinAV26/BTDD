#include "ForDeveloper.h"
#include "Game.h"
#include "GLOBAL.h"

ForDeveloper::ForDeveloper()
    : debugView(sf::FloatRect({0, 0}, {Game::windowWidth, Game::windowHeight})),
      text(font, "", 12),
      fontLoaded(font.openFromFile("Resources/Fonts/Droid Sans Mono Slashed.ttf")) {}

void ForDeveloper::Update(sf::Time deltaTime, sf::RenderWindow &window) {
    //Отладочная информация
    timePeriod += deltaTime.asSeconds();
    if (timePeriod >= 0.1) {
        string = "FPS.......... " + std::to_string(static_cast<int>(round(1.f / deltaTime.asSeconds())));
        string += "\nframeTime(ms) " + std::to_string(deltaTime.asMilliseconds());
        string += "\nmouseX....... " + std::to_string(int(window.mapPixelToCoords(sf::Mouse::getPosition(window)).x));
        string += "\nmouseY....... " + std::to_string(int(window.mapPixelToCoords(sf::Mouse::getPosition(window)).y));
        string += "\npositionX.... " + std::to_string(static_cast<int>(globalPlayerPositionX));
        string += "\npositionY.... " + std::to_string(static_cast<int>(globalPlayerPositionY));
        string += "\npositionZ.... " + std::to_string(static_cast<int>(globalPlayerPositionZ));
        string += "\nspeedX....... " + std::to_string(static_cast<int>(globalPlayerSpeedX));
        string += "\nspeedY....... " + std::to_string(static_cast<int>(globalPlayerSpeedY));
        string += "\nspeedZ....... " + std::to_string(static_cast<int>(globalPlayerSpeedZ));
        string += "\ninAir........ " + std::to_string(globalPlayerInAir);
        string += "\nisJump....... " + std::to_string(globalPlayerIsJump);
        text.setString(string);
        timePeriod = 0;
    }
    text.setPosition({debugView.getCenter().x - Game::windowWidth / 2,
                      debugView.getCenter().y - Game::windowHeight / 2});

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
        debugView.move({400 * deltaTime.asSeconds(), 0});
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
        debugView.move({-400 * deltaTime.asSeconds(), 0});
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
        debugView.move({0, -400 * deltaTime.asSeconds()});
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
        debugView.move({0, 400 * deltaTime.asSeconds()});
}

void ForDeveloper::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    states.transform *= getTransform();
    if (fontLoaded)
        target.draw(text, states);
}




