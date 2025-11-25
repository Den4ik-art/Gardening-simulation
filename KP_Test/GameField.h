#pragma once
#ifndef GAMEFIELD_H
#define GAMEFIELD_H

#include "Plant.h"
#include <SFML/Graphics.hpp>
#include <vector>

using namespace sf;

class GameField {
public:
    GameField(float width, float height, int rows, int cols, Texture& texture);
    void setPosition(float x, float y);
    void draw(RenderWindow& window);
    void plantAtCell(int row, int col, const Plant& plant);
    bool isCellOccupied(int row, int col) const;
    bool canPlaceTree(int row, int col) const; // Метод для перевірки можливості посадки дерева
    void plantTreeAtCell(int row, int col, const Plant& plant); // Метод для посадки дерева
    float getWidth() const { return width; }
    float getHeight() const { return height; }
    int getRows() const { return rows; }
    int getCols() const { return cols; }
    Vector2f getPosition() const { return Vector2f(posX, posY); }

private:
    float width;
    float height;
    int rows;
    int cols;
    float posX;
    float posY;

    struct Cell {
        Sprite sprite;
        bool hasPlant = false;
        std::string plantType; // Додаємо тип рослини для перевірок
    };

    std::vector<std::vector<Cell>> cells;
    std::vector<Plant> plants;
};

#endif