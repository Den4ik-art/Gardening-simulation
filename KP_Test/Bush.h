#pragma once

#include "Plant.h"

enum class BushType {
    Bush1,
    Bush2,
    Bush3,
    Bush4
};

class Bush : public Plant {
public:
    Bush() : Plant(PlantType::Bush) {}
    Bush(BushType type);
    static std::string getTextureFile(BushType type);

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
    BushType type;
};
