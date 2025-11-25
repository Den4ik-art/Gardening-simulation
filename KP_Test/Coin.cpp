#include "Coin.h"

Coin::Coin(const sf::Texture& texture, float x, float y, float scaleX, float scaleY) {
    sprite.setTexture(texture);
    sprite.setScale(scaleX, scaleY);
    sprite.setPosition(x, y);
}

void Coin::setPosition(float x, float y) {
    sprite.setPosition(x, y);
}

void Coin::setScale(float scaleX, float scaleY) {
    sprite.setScale(scaleX, scaleY);
}

void Coin::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}