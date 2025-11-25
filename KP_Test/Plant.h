#pragma once
#include <SFML/Graphics.hpp>
#include <string>

using namespace sf;

enum class PlantType {
    Tree,
    Flower,
    Bush
};



class Plant {
public:
    Plant(const std::string& textureFile) {
        if (!texture.loadFromFile(textureFile)) {
            throw std::runtime_error("Unable to load texture");
        }
        sprite.setTexture(texture);
    }
    Plant(PlantType plantType) : type(plantType) {}

    PlantType getType() const { return type; }

    virtual void setPosition(float x, float y) {
        sprite.setPosition(x, y);
    }

    virtual void setScale(float x, float y) {
        sprite.setScale(x, y);
    }

    virtual Sprite& getSprite() {
        return sprite;
    }

protected:
    int waterLevel = 0; // Рівень води у рослини
    PlantType type;
    Texture texture;
    Sprite sprite;
};