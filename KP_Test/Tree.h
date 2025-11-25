#pragma once

#include "Plant.h"

enum class TreeType {
    Oak,
    Birch,
    Cherry,
    Linden
};

class Tree : public Plant {
public:
    Tree() : Plant(PlantType::Tree) {}
    Tree(TreeType type);
    static std::string getTextureFile(TreeType type);

    void setPosition(float x, float y) override {
        sprite.setPosition(x, y);
    }
    void setScale(float x, float y) override {
        sprite.setScale(x, y);
    }
    Sprite& getSprite() override {
        return sprite;
    }

private:
    TreeType type;
};
