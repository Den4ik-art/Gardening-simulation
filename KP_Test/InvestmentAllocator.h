#pragma once
#include <iostream>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <random>

class InvestmentAllocator {
public:

    InvestmentAllocator(int startCoin, int flowerCost, int bushCost, int treeCost, int flowerShop, int bushShop, int treeShop)
        : startCoin(startCoin), flowerCost(flowerCost), bushCost(bushCost), treeCost(treeCost), flowerShop(flowerShop), bushShop(bushShop), treeShop(treeShop) {}

    void createMatrix(const std::vector<float>& data, float value1, float value2, float value3) {
        if (data.size() != 6) {
            throw std::invalid_argument("Input data vector must have exactly 6 elements");
        }

        matrix = std::vector<std::vector<float>>(4, std::vector<float>(6));
        for (int i = 0; i < 6; ++i) {
            matrix[0][i] = data[i];
            matrix[1][i] = value1 * std::floor((i * static_cast<float>(startCoin) / 5) / flowerCost);
            matrix[2][i] = value2 * std::floor((i * static_cast<float>(startCoin) / 5) / bushCost);
            matrix[3][i] = value3 * std::floor((i * static_cast<float>(startCoin) / 5) / treeCost);
        }
    }

    const std::vector<std::vector<float>>& getMatrix() const {
        return matrix;
    }

    void createNewMatrix() {
        if (matrix.empty() || matrix[0].size() != 6) {
            throw std::invalid_argument("Input matrix must be 4x6");
        }

        std::vector<std::vector<float>> remaindlastRow(3, std::vector<float>(6));
        std::vector<std::vector<float>> lastRow(3, std::vector<float>(6));
        std::vector<std::vector<float>> maxValues(3, std::vector<float>(6));
        lastRow[0] = { 0, (static_cast<float>(startCoin) - 4 * (static_cast<float>(startCoin) / 5)), (static_cast<float>(startCoin) - 3 * (static_cast<float>(startCoin) / 5)), (static_cast<float>(startCoin) - 2 * (static_cast<float>(startCoin) / 5)), (static_cast<float>(startCoin) - static_cast<float>(startCoin) / 5), static_cast<float>(startCoin) };
        lastRow[1] = matrix[3];
        std::reverse(lastRow[1].begin(), lastRow[1].end());
        lastRow[2] = { static_cast<float>(startCoin), (static_cast<float>(startCoin) - 1 * (static_cast<float>(startCoin) / 5)), (static_cast<float>(startCoin) - 2 * (static_cast<float>(startCoin) / 5)), (static_cast<float>(startCoin) - 3 * (static_cast<float>(startCoin) / 5)), (static_cast<float>(startCoin) - 4 * (static_cast<float>(startCoin) / 5)), 0 };

        remaindlastRow[0] = lastRow[0];
        remaindlastRow[1] = lastRow[1];
        remaindlastRow[2] = lastRow[2];

        std::vector<std::vector<float>> newMatrix(6, std::vector<float>(7));
        for (int i = 0; i < 6; ++i) {
            for (int j = 0; j < 7; ++j) {
                if (j == 0) {
                    newMatrix[i][j] = i * startCoin / 5;
                }
                else if (j >= 1 && j < 7 - i) {
                    newMatrix[i][j] = lastRow[1][j - 1 + i] + matrix[2][j - 1];
                }
                else {
                    newMatrix[i][j] = 0;
                }
            }
        }

        for (int i = 0; i < 6; ++i) {
            float maxValue = *std::max_element(newMatrix[i].begin() + 1, newMatrix[i].end());
            maxValues[1][i] = maxValue;
        }

        lastRow[1] = maxValues[1];
        lastRow[2] = { (static_cast<float>(startCoin) - 1 * (static_cast<float>(startCoin) / 5)), (static_cast<float>(startCoin) - 2 * (static_cast<float>(startCoin) / 5)), (static_cast<float>(startCoin) - 3 * (static_cast<float>(startCoin) / 5)), (static_cast<float>(startCoin) - 4 * (static_cast<float>(startCoin) / 5)), 0, 0 };

        std::vector<std::vector<float>> resultMatrix(2, std::vector<float>(6));
        resultMatrix[0] = { 0, (static_cast<float>(startCoin) - 4 * (static_cast<float>(startCoin) / 5)), (static_cast<float>(startCoin) - 3 * (static_cast<float>(startCoin) / 5)), (static_cast<float>(startCoin) - 2 * (static_cast<float>(startCoin) / 5)), (static_cast<float>(startCoin) - startCoin / 5), static_cast<float>(startCoin) };
        for (int i = 0; i < 6; ++i) {
            resultMatrix[1][i] = lastRow[1][i] + matrix[1][i];
        }

        float maxElement = resultMatrix[1][0];
        int flowerI = resultMatrix[0][0];
        int maxIndex = 0;
        for (int i = 1; i < 6; i++) {
            if (resultMatrix[1][i] > maxElement) {
                maxElement = resultMatrix[1][i];
                flowerI = resultMatrix[0][i];
                maxIndex = i;
            }
        }

        int bushI = lastRow[2][maxIndex];
        int treesI = 0;
        for (int i = 0; i < 6; i++) {
            if ((bushI + flowerI) == remaindlastRow[0][i])
                treesI = remaindlastRow[2][i];
        }

        auto applyEvent = [&](float coins, int iter) {
            for (int i = 0; i < iter; ++i) {
                double chance2 = (double)rand() / RAND_MAX;
                if (chance2 <= 0.6) {
                    // Знешкодження хвороби
                }
                else  if (chance2 > 0.6 && chance2 < 0.8) {
                    // Знизити рівень води(посуха)
                    coins -= 3;
                }
                else {
                    // Створення випадкового генератора
                    std::random_device rd;  // Отримання випадкового числа від апаратного пристрою
                    std::mt19937 gen(rd()); // Ініціалізація генератора псевдовипадкових чисел
                    std::uniform_int_distribution<> distrib(0, 6); // Визначення діапазону
                    int random_number = distrib(gen);
                    coins -= 4 * random_number;
                }
            }
            return coins;
        };

        float luckyStartCoins = startCoin;
        float unluckyStartCoins = startCoin;

        float luckyMaxCoins = applyEvent(luckyStartCoins, 4);
        float unluckyMaxCoins = applyEvent(unluckyStartCoins, 12);

        int luckyFlowers = flowerI / flowerCost;
        int luckyBushes = bushI / bushCost;
        int luckyTrees = treesI / treeCost;

        int unluckyFlowers = flowerI / flowerCost;
        int unluckyBushes = bushI / bushCost;
        int unluckyTrees = treesI / treeCost;

        while (luckyMaxCoins < luckyStartCoins) {
            if (luckyFlowers > 0) {
                luckyFlowers -= 1;
                luckyStartCoins -= flowerCost;
            }
            else if (luckyBushes > 0) {
                luckyBushes -= 1;
                luckyStartCoins -= bushCost;
            }
            else {
                luckyTrees -= 1;
                luckyStartCoins -= treeCost;
            }
        }

        while (unluckyMaxCoins < unluckyStartCoins) {
            if (unluckyFlowers > 0) {
                unluckyFlowers -= 1;
                unluckyStartCoins -= flowerCost;
            }
            else if (unluckyBushes > 0) {
                unluckyBushes -= 1;
                unluckyStartCoins -= bushCost;
            }
            else {
                unluckyTrees -= 1;
                unluckyStartCoins -= treeCost;
            }
        }

        std::cout << "\nBest investment:\n";
        std::cout << "Max coins: " << maxElement << std::endl;
        std::cout << "Flowers: " << (flowerI / flowerCost) << "||| coins = " << flowerI << std::endl;
        std::cout << "Bushes: " << (bushI / bushCost) << "||| coins = " << bushI << std::endl;
        std::cout << "Trees: " << (treesI / treeCost) << "||| coins = " << treesI << std::endl;

        std::cout << "\nBest investment and lucky:\n";
        luckyMaxCoins = maxElement - ((((flowerI / flowerCost) - luckyFlowers) * flowerShop) + (((bushI / bushCost) - luckyBushes) * bushShop) + (((treesI / treeCost) - luckyTrees) * treeShop));
        std::cout << "Max coins: " << luckyMaxCoins << std::endl;
        std::cout << "Flowers: " << luckyFlowers << "||| coins = " << luckyFlowers * flowerCost << std::endl;
        std::cout << "Bushes: " << luckyBushes << "||| coins = " << luckyBushes * bushCost << std::endl;
        std::cout << "Trees: " << luckyTrees << "||| coins = " << luckyTrees * treeCost << std::endl;

        std::cout << "\nBest investment and unlucky:\n";
        unluckyMaxCoins = maxElement - ((((flowerI / flowerCost) - unluckyFlowers) * flowerShop) + (((bushI / bushCost) - unluckyBushes) * bushShop) + (((treesI / treeCost) - unluckyTrees) * treeShop));
        std::cout << "Max coins: " << unluckyMaxCoins << std::endl;
        std::cout << "Flowers: " << unluckyFlowers << "||| coins = " << unluckyFlowers * flowerCost << std::endl;
        std::cout << "Bushes: " << unluckyBushes << "||| coins = " << unluckyBushes * bushCost << std::endl;
        std::cout << "Trees: " << unluckyTrees << "||| coins = " << unluckyTrees * treeCost << std::endl;
    }


private:
    float startCoin;
    int flowerCost;
    int bushCost;
    int treeCost;
    int flowerShop;
    int bushShop;
    int treeShop;
    std::vector<std::vector<float>> matrix;
};
