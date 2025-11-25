#include "Flower.h"

Flower::Flower(FlowerType type) : Plant(getTextureFile(type)), type(type) {}

std::string Flower::getTextureFile(FlowerType type) {
    switch (type) {
    case FlowerType::Rose: return "C:/Users/Asus/Desktop/KP_Test/KP_Test/image/rose.png";
    case FlowerType::PinkTulip: return "C:/Users/Asus/Desktop/KP_Test/KP_Test/image/Tulip.png";
    case FlowerType::RedTulip: return "C:/Users/Asus/Desktop/KP_Test/KP_Test/image/Tulip_red.png";
    case FlowerType::Daisy: return "C:/Users/Asus/Desktop/KP_Test/KP_Test/image/Chamomile.png";
    case FlowerType::Violet: return "C:/Users/Asus/Desktop/KP_Test/KP_Test/image/Violets.png";
    case FlowerType::BlueViolet: return "C:/Users/Asus/Desktop/KP_Test/KP_Test/image/Violets_blue.png";
    default: throw std::invalid_argument("Unknown flower type");
    }
}
