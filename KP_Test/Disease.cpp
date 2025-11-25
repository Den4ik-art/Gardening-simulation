#include "Disease.h"
#include <iostream>

Disease::Disease(const std::string& textureFile, float x, float y, float a, float b) {
    if (!texture.loadFromFile(textureFile)) {
        throw std::runtime_error("Failed to load texture: " + textureFile);
    }
    sprite.setTexture(texture);
    sprite.setPosition(x, y);
    sprite.setScale(a, b);
}

void Disease::setPosition(float x, float y) {
    sprite.setPosition(x, y);
}

float Disease::getX() const {
    return sprite.getPosition().x;
}

float Disease::getY() const {
    return sprite.getPosition().y;
}

void Disease::setScale(float scaleX, float scaleY) {
    sprite.setScale(scaleX, scaleY);
}

sf::Sprite& Disease::getSprite() {
    return sprite;
}

void Disease::generateDisease(float xMin, float xMax, float yMin, float yMax) {
float posX = xMin + static_cast <float> (rand()) / (static_cast <float> (RAND_MAX / (xMax - xMin)));
            float posY = yMin + static_cast <float> (rand()) / (static_cast <float> (RAND_MAX / (yMax - yMin)));
            sprite.setPosition(posX, posY);
}

