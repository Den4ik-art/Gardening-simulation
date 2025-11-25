#include "Tree.h"

Tree::Tree(TreeType type) : Plant(getTextureFile(type)), type(type) {}

std::string Tree::getTextureFile(TreeType type) {
    switch (type) {
    case TreeType::Oak: return "C:/Users/Asus/Desktop/KP_Test/KP_Test/image/Oak.png";
    case TreeType::Birch: return "C:/Users/Asus/Desktop/KP_Test/KP_Test/image/Birch.png";
    case TreeType::Cherry: return "C:/Users/Asus/Desktop/KP_Test/KP_Test/image/Cherry.png";
    case TreeType::Linden: return "C:/Users/Asus/Desktop/KP_Test/KP_Test/image/Linden.png";
    default: throw std::invalid_argument("Unknown tree type");
    }
}
