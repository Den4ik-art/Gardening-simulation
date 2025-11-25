#pragma once

#include "Plant.h"

enum class FlowerType {
    Rose, 
    PinkTulip,
    RedTulip,
    Daisy,
    Violet,
    BlueViolet
};

class Flower : public Plant {
public:
    Flower() : Plant(PlantType::Flower) {}
    Flower(FlowerType type);
    static std::string getTextureFile(FlowerType type);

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
    FlowerType type;
};
