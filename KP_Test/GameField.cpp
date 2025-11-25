#include "GameField.h"

GameField::GameField(float width, float height, int rows, int cols, Texture& texture)
    : width(width), height(height), rows(rows), cols(cols), posX(0), posY(0) {
    cells.resize(rows, std::vector<Cell>(cols));
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            cells[i][j].sprite.setTexture(texture);
            cells[i][j].sprite.setScale(width / (cols * texture.getSize().x), height / (rows * texture.getSize().y));
            cells[i][j].sprite.setPosition(j * (width / cols) + posX, i * (height / rows) + posY);
        }
    }
}

void GameField::setPosition(float x, float y) {
    posX = x;
    posY = y;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            cells[i][j].sprite.setPosition(j * (width / cols) + posX, i * (height / rows) + posY);
        }
    }
}

void GameField::draw(RenderWindow& window) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            window.draw(cells[i][j].sprite);
        }
    }

    for (auto& plant : plants) {
        window.draw(plant.getSprite());
    }
}

void GameField::plantAtCell(int row, int col, const Plant& plant) {
    if (row >= 0 && row < rows && col >= 0 && col < cols) {
        Plant newPlant = plant;
        float cellWidth = width / cols;
        float cellHeight = height / rows;
        float x = col * cellWidth + posX;
        float y = row * cellHeight + posY;

        newPlant.setPosition(x, y);
        newPlant.setScale(cellWidth / newPlant.getSprite().getTexture()->getSize().x,
            cellHeight / newPlant.getSprite().getTexture()->getSize().y);

        plants.push_back(newPlant);
        cells[row][col].hasPlant = true;
    }
}

bool GameField::isCellOccupied(int row, int col) const {
    if (row >= 0 && row < rows && col >= 0 && col < cols) {
        return cells[row][col].hasPlant;
    }
    return false;
}

bool GameField::canPlaceTree(int row, int col) const {
    // Перевіряємо, чи можна посадити дерево 3x3 у вказаній позиції
    for (int i = row - 1; i <= row + 1; ++i) {
        for (int j = col - 1; j <= col + 1; ++j) {
            if (i < 0 || i >= rows || j < 0 || j >= cols || cells[i][j].hasPlant) {
                return false;
            }
        }
    }
    return true;
}

void GameField::plantTreeAtCell(int row, int col, const Plant& plant) {
    if (canPlaceTree(row, col)) {
        Plant newPlant = plant;
        float cellWidth = width / cols;
        float cellHeight = height / rows;
        float x = col * cellWidth + posX;
        float y = row * cellHeight + posY;

        newPlant.setPosition(x, y);
        newPlant.setScale(cellWidth / newPlant.getSprite().getTexture()->getSize().x,
            cellHeight / newPlant.getSprite().getTexture()->getSize().y);

        plants.push_back(newPlant);

        // Маркуємо відповідні клітинки як зайняті і позначаємо тип рослини як "дерево"
        for (int i = row - 1; i <= row + 1; ++i) {
            for (int j = col - 1; j <= col + 1; ++j) {
                cells[i][j].hasPlant = true;
                cells[i][j].plantType = "tree";
            }
        }
    }
}

