#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>

// Оголошення класу для представлення рослин
class PlantData {
public:
    enum class Type {
        Tree,
        Flower,
        Bush
    };

    // Конструктор класу PlantData
    PlantData(Type type, sf::Vector2f position, int waterLevel, int growth)
        : type(type), position(position), waterLevel(waterLevel), growth(growth) {}

    // Метод для виведення даних про рослину
    void print() const {
        std::cout << "Type: " << static_cast<int>(type) << ", Position: (" << position.x << ", " << position.y
            << "), Water Level: " << waterLevel << ", Growth: " << growth << std::endl;
    }

    // Метод для встановлення нового значення росту
    void setGrowth(int newGrowth) {
        growth = newGrowth;
    }

    // Метод для отримання типу рослини
    Type getType() const {
        return type;
    }

    // Метод для встановлення нової кількості води
    void setWaterLevel(int newWaterLevel) {
        waterLevel = newWaterLevel;
    }

    // Метод для значення росту
    int getGrowth() const {
        return growth;
    }

    // Метод для значення росту
    int getWater() const {
        return waterLevel;
    }

    // Метод для збільшення значення росту
    void increaseGrowth(int amount) {
        growth += amount;
        if (growth > 100)
            growth = 100;
    }

    // Метод для зменшення кількості води
    void decreaseWaterLevel(int amount) {
        waterLevel -= amount;
        if (waterLevel < 0) {
            waterLevel = 0;  // Кількість води не може бути від'ємною
        }
    }

    // Метод для збільшення кількості води
    void increaseWaterLevel(int amount) {
        waterLevel += amount;
        if (waterLevel > 100)
            waterLevel = 100;
    }

    // Метод для збільшення рівня води у всіх рослин
    void waterPlants(std::vector<PlantData>& plants, int amount) {
        for (auto& plant : plants) {
            plant.increaseWaterLevel(amount);
        }
    }

    // Метод для зменшення рівня води у всіх рослин
    void dehydratePlants(std::vector<PlantData>& plants, int amount) {
        for (auto& plant : plants) {
            plant.decreaseWaterLevel(amount);
        }
    }

private:
    Type type;               // Тип рослини
    sf::Vector2f position;   // Позиція рослини на полі
    int waterLevel;          // Кількість води
    int growth;              // Рівень росту
};