#pragma once
#include <SFML/Graphics.hpp>

class Coin {
public:
    Coin(const sf::Texture& texture, float x, float y, float scaleX, float scaleY);

    void setPosition(float x, float y);
    void setScale(float scaleX, float scaleY);
    void draw(sf::RenderWindow& window);

private:
    sf::Sprite sprite;
};