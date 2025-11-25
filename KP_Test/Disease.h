#pragma once
#ifndef DISEASE_H
#define DISEASE_H

#include <SFML/Graphics.hpp>
#include <string>
#include <chrono>

class Disease {
public:
    Disease(const std::string& textureFile, float x, float y, float a, float b);
    void setPosition(float x, float y);
    float getX() const;
    float getY() const;
    void setScale(float scaleX, float scaleY);
    sf::Sprite& getSprite();
    void generateDisease(float xMin, float xMax, float yMin, float yMax);

private:
    sf::Texture texture;
    sf::Sprite sprite;
};

#endif
