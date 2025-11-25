#include "Bush.h"

Bush::Bush(BushType type) : Plant(getTextureFile(type)), type(type) {}


std::string Bush::getTextureFile(BushType type) {
    switch (type) {
    case BushType::Bush1: return "C:/Users/Asus/Desktop/KP_Test/KP_Test/image/bush1.png";
    case BushType::Bush2: return "C:/Users/Asus/Desktop/KP_Test/KP_Test/image/bush2.png";
    case BushType::Bush3: return "C:/Users/Asus/Desktop/KP_Test/KP_Test/image/bush3.png";
    case BushType::Bush4: return "C:/Users/Asus/Desktop/KP_Test/KP_Test/image/bush4.png";
    default: throw std::invalid_argument("Unknown bush type");
    }
}
