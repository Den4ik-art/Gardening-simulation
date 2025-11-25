#include <iostream>
#include "Flower.h"
#include "Tree.h"
#include "Bush.h"
#include "Plant.h"
#include "GameField.h"
#include "TimeManager.h"
#include "Coin.h"
#include "PlantData.cpp"
#include "Disease.h"
#include "InvestmentAllocator.h"
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <SFML/Graphics.hpp>
#include <Windows.h>

using namespace std;
using namespace sf;

int main() {
    // Створення вікна розміром 1000x800
    RenderWindow window(VideoMode(1000, 800), "My game in the garden");

    // Завантаження шрифту
    Font font;
    if (!font.loadFromFile("C:/Users/Asus/Desktop/KP_Test/KP_Test/fonts/ArialNarrow.ttf")) {
        return EXIT_FAILURE;
    }

    // Створення кнопки "Розпочати гру"
    RectangleShape startButton(Vector2f(200.0f, 50.0f)); // Розмір кнопки
    startButton.setPosition(400, 375); // Позиція кнопки
    startButton.setFillColor(Color(200, 200, 200)); // Колір кнопки

    // Створення тексту для кнопки "Розпочати гру"
    Text startText("Start the game", font, 24);
    startText.setFillColor(Color::Black);
    FloatRect textBounds = startText.getLocalBounds();
    startText.setOrigin(textBounds.left + textBounds.width / 2.0f, textBounds.top + textBounds.height / 2.0f); // Центрування тексту
    startText.setPosition(startButton.getPosition().x + startButton.getSize().x / 2.0f, startButton.getPosition().y + startButton.getSize().y / 2.0f);

    // Створення кнопки "Правила"
    RectangleShape rulesButton(Vector2f(200.0f, 50.0f)); // Розмір кнопки
    rulesButton.setPosition(400, 450); // Позиція кнопки
    rulesButton.setFillColor(Color(200, 200, 200)); // Колір кнопки

    // Створення тексту для кнопки "Правила"
    Text rulesText("Rules", font, 24);
    rulesText.setFillColor(Color::Black);
    FloatRect rulesTextBounds = rulesText.getLocalBounds();
    rulesText.setOrigin(rulesTextBounds.left + rulesTextBounds.width / 2.0f, rulesTextBounds.top + rulesTextBounds.height / 2.0f); // Центрування тексту
    rulesText.setPosition(rulesButton.getPosition().x + rulesButton.getSize().x / 2.0f, rulesButton.getPosition().y + rulesButton.getSize().y / 2.0f);

    // Створення вікна з правилами
    RectangleShape rulesWindow(Vector2f(600.0f, 450.0f)); // Розмір вікна з правилами
    rulesWindow.setPosition(window.getSize().x / 2.0f - rulesWindow.getSize().x / 2.0f, window.getSize().y / 2.0f - rulesWindow.getSize().y / 2.0f); // Позиція вікна з правилами
    rulesWindow.setFillColor(Color(240, 240, 240)); // Колір вікна з правилами
    rulesWindow.setOutlineColor(Color::Black); // Колір контуру вікна з правилами
    rulesWindow.setOutlineThickness(2.0f); // Товщина контуру

    // Створення тексту для вікна з правилами
    Text rulesWindowText("Welcome to the \"Gardener\" game!\n\nThis is an exciting virtual world where you can manage your \nown garden.Various types of plants are available in the game, \nincluding flowers, bushes, and trees, each with its own growth \nand care conditions. Plant flowers, take care of them, collect \nfruits and flowers, and sell them for in-game coins.Expand your \ngarden by purchasing new beds and improve it by acquiring \nadditional resources.The game also offers realistic time \nmanagement, including day and night changes, as well \nas season changes.\n\nEnjoy the game and best of luck in developing your garden!", font, 24);
    rulesWindowText.setFillColor(Color::Black);
    rulesWindowText.setPosition(rulesWindow.getPosition().x + 20.0f, rulesWindow.getPosition().y + 20.0f); // Позиція тексту вікна з правилами

    // Змінна, що вказує, чи видиме вікно з правилами
    bool rulesVisible = false;

    // Завантаження зображення садівника
    Texture rulesTexture;
    if (!rulesTexture.loadFromFile("C:/Users/Asus/Desktop/KP_Test/KP_Test/image/people.png")) {
        return EXIT_FAILURE;
    }
    Sprite rulesSprite(rulesTexture);
    rulesSprite.setScale(0.8f, 0.8f); // Масштабування зображення садівника
    rulesSprite.setPosition(680, 450); // Позиція зображення садівника

    // Створення кнопки "Повернутися"
    RectangleShape backButton(Vector2f(100.0f, 50.0f)); // Розмір кнопки
    backButton.setPosition(475, 720); // Позиція кнопки
    backButton.setFillColor(Color(200, 200, 200)); // Колір кнопки

    // Створення тексту для кнопки "Повернутися"
    Text backText("Back", font, 24);
    backText.setFillColor(Color::Black);
    FloatRect backTextBounds = backText.getLocalBounds();
    backText.setOrigin(backTextBounds.left + backTextBounds.width / 2.0f, backTextBounds.top + backTextBounds.height / 2.0f); // Центрування тексту
    backText.setPosition(backButton.getPosition().x + backButton.getSize().x / 2.0f, backButton.getPosition().y + backButton.getSize().y / 2.0f);

    // Завантаження зображення заднього фону
    Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("C:/Users/Asus/Desktop/KP_Test/KP_Test/image/background.jpg")) {
        return EXIT_FAILURE;
    }
    Sprite background(backgroundTexture);
    background.setScale(static_cast<float>(window.getSize().x) / backgroundTexture.getSize().x, static_cast<float>(window.getSize().y) / backgroundTexture.getSize().y);

    // Створення кнопки "Вийти"
    RectangleShape exitButton(Vector2f(100.0f, 50.0f)); // Розмір кнопки
    exitButton.setPosition(850, 725); // Позиція кнопки
    exitButton.setFillColor(Color(200, 200, 200)); // Колір кнопки

    // Створення тексту для кнопки "Вийти"
    Text exitText("Exit", font, 24);
    exitText.setFillColor(Color::Black);
    FloatRect exitTextBounds = exitText.getLocalBounds();
    exitText.setOrigin(exitTextBounds.left + exitTextBounds.width / 2.0f, exitTextBounds.top + exitTextBounds.height / 2.0f); // Центрування тексту
    exitText.setPosition(exitButton.getPosition().x + exitButton.getSize().x / 2.0f, exitButton.getPosition().y + exitButton.getSize().y / 2.0f);

    // Завантаження зображення заднього фону
    Texture backgroundTexture_1;
    if (!backgroundTexture_1.loadFromFile("C:/Users/Asus/Desktop/KP_Test/KP_Test/image/background_1.jpg")) {
        return EXIT_FAILURE;
    }
    Sprite background_1(backgroundTexture_1);
    background_1.setScale(static_cast<float>(window.getSize().x) / backgroundTexture_1.getSize().x, static_cast<float>(window.getSize().y) / backgroundTexture_1.getSize().y);

    // Змінна, що вказує, чи почалася гра
    bool gameStarted = false;

    // Створення кнопки "Меню"
    RectangleShape menuButton(Vector2f(80.0f, 40.0f)); // Розмір кнопки
    menuButton.setPosition(20, 20); // Позиція кнопки
    menuButton.setFillColor(Color(200, 200, 200)); // Колір кнопки

    // Створення тексту для кнопки "Меню"
    Text menuText("Pause", font, 24);
    menuText.setFillColor(Color::Black);
    FloatRect menuTextBounds = menuText.getLocalBounds();
    menuText.setOrigin(menuTextBounds.left + menuTextBounds.width / 2.0f, menuTextBounds.top + menuTextBounds.height / 2.0f); // Центрування тексту
    menuText.setPosition(menuButton.getPosition().x + menuButton.getSize().x / 2.0f, menuButton.getPosition().y + menuButton.getSize().y / 2.0f);

    // Створення вікна меню
    RectangleShape menuWindow(Vector2f(200.0f, 100.0f)); // Розмір вікна меню
    menuWindow.setPosition(window.getSize().x / 2.0f - menuWindow.getSize().x / 2.0f, window.getSize().y / 2.0f - menuWindow.getSize().y / 2.0f); // Позиція вікна меню
    menuWindow.setFillColor(Color(200, 200, 200)); // Колір вікна меню
    menuWindow.setOutlineColor(Color::Black); // Колір контуру вікна меню
    menuWindow.setOutlineThickness(2.0f); // Товщина контуру

    // Створення тексту для вікна меню
    Text continueText("Continue", font, 24);
    continueText.setFillColor(Color::Black);
    continueText.setPosition(menuWindow.getPosition().x + 20.0f, menuWindow.getPosition().y + 20.0f); // Позиція тексту "Продовжити гру"

    Text quitText("Quit", font, 24);
    quitText.setFillColor(Color::Black);
    quitText.setPosition(menuWindow.getPosition().x + 20.0f, menuWindow.getPosition().y + 60.0f); // Позиція тексту "Завершити гру"

    // Завантаження текстури для ігрового поля
    Texture fieldTexture;
    if (!fieldTexture.loadFromFile("C:/Users/Asus/Desktop/KP_Test/KP_Test/image/ground.jpg")) {
        return EXIT_FAILURE;
    }

    float fieldWidth = 650;
    float fieldHeight = 650;

    // Створення ігрового поля
    GameField gameField(650, 650, 15, 15, fieldTexture);
    // Встановлення позиції ігрового поля всередині вікна
    gameField.setPosition((window.getSize().x - 600) / 2, (window.getSize().y - 600) / 2);

    bool menuVisible = false; // Флаг, що вказує, чи видиме вікно меню

    // Створення вікна меню
    RectangleShape menuDNS(Vector2f(160.0f, 300.0f)); // Збільшений розмір вікна меню
    menuDNS.setPosition(10, 490); // Позиція вікна меню
    menuDNS.setFillColor(Color(200, 200, 200)); // Колір вікна меню
    menuDNS.setOutlineColor(Color::Black); // Колір контуру вікна меню
    menuDNS.setOutlineThickness(2.0f); // Товщина контуру

    // Створення тексту сезону
    Text menuSeasonText("Season", font, 24);
    menuSeasonText.setFillColor(Color::Black);
    menuSeasonText.setPosition(55, 500);

    // Створення тексту Доба дня
    Text menuDayNightText("Time of day", font, 24);
    menuDayNightText.setFillColor(Color::Black);
    menuDayNightText.setPosition(40, 645);


    // Створення об'єкту TimeManager
    TimeManager timeManager;

    timeManager.startTimer();
    // Створення спрайтів для іконок дня/ночі та сезонів
    Sprite dayNightIconSprite(timeManager.getDayNightIcon());
    Sprite seasonIconSprite(timeManager.getSeasonIcon());

    // Встановлення масштабу для іконок
    float iconScale = 0.2f; // Масштаб для зменшення іконок до 50% від оригінального розміру
    dayNightIconSprite.setScale(iconScale, iconScale);
    seasonIconSprite.setScale(iconScale, iconScale);

    // Текст для відображення кількості монет
    int coinsCount = 150;
    Text coinText;
    coinText.setFont(font);
    coinText.setCharacterSize(24);
    coinText.setFillColor(Color::Black);
    coinText.setPosition(810, 35);
    coinText.setString(to_string(coinsCount));
    
    // Створення вікна меню
    RectangleShape menuСoin(Vector2f(180.0f, 60.0f)); // Збільшений розмір вікна меню
    menuСoin.setPosition(780, 20); // Позиція вікна меню
    menuСoin.setFillColor(Color(200, 200, 200)); // Колір вікна меню
    menuСoin.setOutlineColor(Color::Black); // Колір контуру вікна меню
    menuСoin.setOutlineThickness(2.0f); // Товщина контуру

    // Завантаження зображення монети
    Texture coinTexture;
    if (!coinTexture.loadFromFile("C:/Users/Asus/Desktop/KP_Test/KP_Test/image/coin.png")) {
        return EXIT_FAILURE;
    }
    Sprite coinSprite(coinTexture);
    coinSprite.setScale(0.08f, 0.08f); // Масштабування зображення монети
    coinSprite.setPosition(910, 30); // Позиція зображення монети
    // Вектор для зберігання монет
    vector<Coin> coins;

    // Додаємо кілька монет у різні позиції та з різним масштабом
    coins.emplace_back(coinTexture, 910, 30, 0.08f, 0.08f);

    // Створення вікна магазину
    RectangleShape menuShop(Vector2f(140.0f, 695.0f)); // Збільшений розмір вікна магазину
    menuShop.setPosition(855, 100); // Позиція вікна магазину
    menuShop.setFillColor(Color(200, 200, 200)); // Колір вікна магазину
    menuShop.setOutlineColor(Color::Black); // Колір контуру вікна магазину
    menuShop.setOutlineThickness(2.0f); // Товщина контуру

    coins.emplace_back(coinTexture, 898, 170, 0.04f, 0.04f);
    coins.emplace_back(coinTexture, 963, 170, 0.04f, 0.04f);
    coins.emplace_back(coinTexture, 898, 270, 0.04f, 0.04f);
    coins.emplace_back(coinTexture, 963, 270, 0.04f, 0.04f);
    coins.emplace_back(coinTexture, 898, 370, 0.04f, 0.04f);
    coins.emplace_back(coinTexture, 963, 370, 0.04f, 0.04f);
    coins.emplace_back(coinTexture, 898, 470, 0.04f, 0.04f);
    coins.emplace_back(coinTexture, 963, 470, 0.04f, 0.04f);
    coins.emplace_back(coinTexture, 898, 570, 0.04f, 0.04f);
    coins.emplace_back(coinTexture, 963, 570, 0.04f, 0.04f);
    coins.emplace_back(coinTexture, 898, 670, 0.04f, 0.04f);
    coins.emplace_back(coinTexture, 963, 670, 0.04f, 0.04f);
    coins.emplace_back(coinTexture, 898, 770, 0.04f, 0.04f);
    coins.emplace_back(coinTexture, 963, 770, 0.04f, 0.04f);
    coins.emplace_back(coinTexture, 535, 40, 0.04f, 0.04f);
    coins.emplace_back(coinTexture, 690, 40, 0.04f, 0.04f);
    // Створення вектора текстових об'єктів
    std::vector<sf::Text> menuShopTexts;
    int h = 0;
    // Створення текстових об'єктів і додавання їх до вектора
    for (int i = 0; i < 14; ++i) {
        sf::Text text("", font, 16); // Ініціалізація текстового об'єкта з порожнім рядком
        if (i < 6)
            text.setString("5");
        else if (i >= 6 && i < 10)
            text.setString("10");
        else
            text.setString("20");

        text.setFillColor(sf::Color::Black);

        // Встановлення координат для кожного тексту
        if (i % 2 == 0)
            text.setPosition(883, 170 + h * 100);
        else
        {
            text.setPosition(948, 170 + h * 100);
            h++;
        }

        menuShopTexts.push_back(text);
    }

    std::vector<Plant*> plants;

    // Створення рослин
    Flower* rose = new Flower(FlowerType::Rose);
    Flower* pinkTulip = new Flower(FlowerType::PinkTulip);
    Flower* redTulip = new Flower(FlowerType::RedTulip);
    Flower* daisy = new Flower(FlowerType::Daisy);
    Flower* violet = new Flower(FlowerType::Violet);
    Flower* blueViolet = new Flower(FlowerType::BlueViolet);
    Bush* bush1 = new Bush(BushType::Bush1);
    Bush* bush2 = new Bush(BushType::Bush2);
    Bush* bush3 = new Bush(BushType::Bush3);
    Bush* bush4 = new Bush(BushType::Bush4);
    Tree* oak = new Tree(TreeType::Oak);
    Tree* birch = new Tree(TreeType::Birch);
    Tree* cherry = new Tree(TreeType::Cherry);
    Tree* linden = new Tree(TreeType::Linden);

    // Додавання рослин до вектора
    plants.push_back(rose);
    plants.push_back(pinkTulip);
    plants.push_back(redTulip);
    plants.push_back(daisy);
    plants.push_back(violet);
    plants.push_back(blueViolet);
    plants.push_back(bush1);
    plants.push_back(bush2);
    plants.push_back(bush3);
    plants.push_back(bush4);
    plants.push_back(oak);
    plants.push_back(birch);
    plants.push_back(cherry);
    plants.push_back(linden);

    // Встановлення позицій
    rose->setPosition(858, 102);
    pinkTulip->setPosition(928, 102);
    redTulip->setPosition(858, 202);
    daisy->setPosition(928, 202);
    violet->setPosition(858, 302);
    blueViolet->setPosition(928, 302);
    bush1->setPosition(858, 402);
    bush2->setPosition(928, 402);
    bush3->setPosition(858, 502);
    bush4->setPosition(928, 502);
    oak->setPosition(858, 602);
    birch->setPosition(928, 602);
    cherry->setPosition(858, 702);
    linden->setPosition(928, 702);

    // Встановлення масштабу
    rose->setScale(0.125f, 0.125f);
    pinkTulip->setScale(0.125f, 0.125f);
    redTulip->setScale(0.125f, 0.125f);
    daisy->setScale(0.125f, 0.125f);
    violet->setScale(0.125f, 0.125f);
    blueViolet->setScale(0.125f, 0.125f);
    bush1->setScale(0.125f, 0.125f);
    bush2->setScale(0.125f, 0.125f);
    bush3->setScale(0.125f, 0.125f);
    bush4->setScale(0.125f, 0.125f);
    oak->setScale(0.125f, 0.125f);
    birch->setScale(0.125f, 0.125f);
    cherry->setScale(0.125f, 0.125f);
    linden->setScale(0.125f, 0.125f);


    // Завантаження текстури для хвороб
    sf::Texture diseaseTexture;
    if (!diseaseTexture.loadFromFile("C:/Users/Asus/Desktop/KP_Test/KP_Test/image/dengerous.png")) {
        std::cerr << "Error loading disease texture" << std::endl;
        return -1;
    }
    Sprite diseaseSprite(diseaseTexture);
    diseaseSprite.setScale(0.08f, 0.08f); // Масштабування зображення хвороб
    diseaseSprite.setPosition(610, 30); // Позиція зображення хвороб
    // Завантаження текстури для води

    sf::Texture waterTexture;
    if (!waterTexture.loadFromFile("C:/Users/Asus/Desktop/KP_Test/KP_Test/image/water.png")) {
        std::cerr << "Error loading disease texture" << std::endl;
        return -1;
    }
    Sprite waterSprite(waterTexture);
    waterSprite.setScale(0.08f, 0.08f); // Масштабування зображення води
    waterSprite.setPosition(460, 30); // Позиція зображення води

    // Створення вікна меню хвороб та води
    RectangleShape menuDW(Vector2f(320.0f, 60.0f)); // Збільшений розмір вікна меню хвороб та води
    menuDW.setPosition(440, 20); // Позиція вікна меню хвороб та води
    menuDW.setFillColor(Color(200, 200, 200)); // Колір вікна меню хвороб та води
    menuDW.setOutlineColor(Color::Black); // Колір контуру вікна меню хвороб та води
    menuDW.setOutlineThickness(2.0f); // Товщина контуру
    // Створення тексту хвороб та води
    Text menuDWText(" = 1                         = 4", font, 24);
    menuDWText.setFillColor(Color::Black);
    menuDWText.setPosition(500, 35);


    Plant* currentPlant = nullptr;
    bool plantingMode = false;

    RectangleShape roseButton(Vector2f(50, 50));
    roseButton.setPosition(863, 107);
    roseButton.setFillColor(Color::Red);

    RectangleShape pinkTulipButton(Vector2f(50, 50));
    pinkTulipButton.setPosition(933, 107);
    pinkTulipButton.setFillColor(Color::Magenta);

    RectangleShape redTulipButton(Vector2f(50, 50));
    redTulipButton.setPosition(863, 207);
    redTulipButton.setFillColor(Color::Red);

    RectangleShape WhiteDaisyButton(Vector2f(50, 50));
    WhiteDaisyButton.setPosition(933, 207);
    WhiteDaisyButton.setFillColor(Color::White);

    RectangleShape VioletButton(Vector2f(50, 50));
    VioletButton.setPosition(863, 307);
    VioletButton.setFillColor(Color::Blue);

    RectangleShape BlueVioletButton(Vector2f(50, 50));
    BlueVioletButton.setPosition(933, 307);
    BlueVioletButton.setFillColor(Color::Blue);

    RectangleShape Bush1Button(Vector2f(50, 50));
    Bush1Button.setPosition(863, 407);
    Bush1Button.setFillColor(Color::Blue);

    RectangleShape Bush2Button(Vector2f(50, 50));
    Bush2Button.setPosition(933, 407);
    Bush2Button.setFillColor(Color::Blue);

    RectangleShape Bush3Button(Vector2f(50, 50));
    Bush3Button.setPosition(863, 507);
    Bush3Button.setFillColor(Color::Blue);

    RectangleShape Bush4Button(Vector2f(50, 50));
    Bush4Button.setPosition(933, 507);
    Bush4Button.setFillColor(Color::Blue);

    RectangleShape OakButton(Vector2f(50, 50));
    OakButton.setPosition(863, 607);
    OakButton.setFillColor(Color::Blue);

    RectangleShape BirchButton(Vector2f(50, 50));
    BirchButton.setPosition(933, 607);
    BirchButton.setFillColor(Color::Blue);

    RectangleShape CherryButton(Vector2f(50, 50));
    CherryButton.setPosition(863, 707);
    CherryButton.setFillColor(Color::Blue);

    RectangleShape LindenButton(Vector2f(50, 50));
    LindenButton.setPosition(933, 707);
    LindenButton.setFillColor(Color::Blue);

    RectangleShape Watering(Vector2f(50, 50));
    Watering.setPosition(450, 25);
    Watering.setFillColor(Color::Blue);

    bool IsTree = false;

    vector<PlantData> plantsPoints; // Масив даних про рослини

    // Створення об'єкта хвороби
    Disease disease("C:/Users/Asus/Desktop/KP_Test/KP_Test/image/dengerous.png", 712.0f, 30.0f, 0.08f, 0.08f);

    Disease diseaseWater("C:/Users/Asus/Desktop/KP_Test/KP_Test/image/diseaseWater.png", 562.0f, 30.0f, 0.08f, 0.08f);

    double chance = (double)rand() / RAND_MAX;

    sf::Texture ShopTexture;
    if (!ShopTexture.loadFromFile("C:/Users/Asus/Desktop/KP_Test/KP_Test/image/Shop.png")) {
        std::cerr << "Error loading disease texture" << std::endl;
        return -1;
    }
    Sprite ShopSprite(ShopTexture);
    ShopSprite.setScale(0.115f, 0.115f); // Масштабування зображення води
    ShopSprite.setPosition(350, 20); // Позиція зображення води

    // Створення вікна магазину
    RectangleShape menuShopGo(Vector2f(60.0f, 60.0f)); // Збільшений розмір вікна магазину
    menuShopGo.setPosition(350, 20); // Позиція вікна магазину
    menuShopGo.setFillColor(Color(200, 200, 200)); // Колір вікна магазину
    menuShopGo.setOutlineColor(Color::Black); // Колір контуру вікна магазину
    menuShopGo.setOutlineThickness(2.0f); // Товщина контуру

    RectangleShape ShopGo(Vector2f(60, 60));
    ShopGo.setPosition(350, 20);
    ShopGo.setFillColor(Color::Blue);

    // Створення текстури алгоритму
    sf::Texture BrainTexture;
    if (!BrainTexture.loadFromFile("C:/Users/Asus/Desktop/KP_Test/KP_Test/image/brain.png")) {
        std::cerr << "Error loading disease texture" << std::endl;
        return -1;
    }
    Sprite BrainSprite(BrainTexture);
    BrainSprite.setScale(0.115f, 0.115f); // Масштабування текстури алгоритму
    BrainSprite.setPosition(250, 20); // Позиція текстури алгоритму

    // Створення вікна алгоритму
    RectangleShape menuBrain(Vector2f(60.0f, 60.0f)); // Збільшений розмір вікна алгоритму
    menuBrain.setPosition(250, 20); // Позиція вікна алгоритму
    menuBrain.setFillColor(Color(200, 200, 200)); // Колір вікна алгоритму
    menuBrain.setOutlineColor(Color::Black); // Колір контуру вікна алгоритму
    menuBrain.setOutlineThickness(2.0f); // Товщина контуру

    // Створення кнопки алгоритму
    RectangleShape Brain(Vector2f(60, 60));
    Brain.setPosition(250, 20);
    Brain.setFillColor(Color::Blue);

    // Завантаження зображення заднього фону
    Texture WinTexture;
    if (!WinTexture.loadFromFile("C:/Users/Asus/Desktop/KP_Test/KP_Test/image/background2.jpg")) {
        return EXIT_FAILURE;
    }
    Sprite WinSprite(WinTexture);
    WinSprite.setScale(static_cast<float>(window.getSize().x) / WinTexture.getSize().x, static_cast<float>(window.getSize().y) / WinTexture.getSize().y);

    // Створення кнопки "Вийти"
    RectangleShape WinButton(Vector2f(100.0f, 50.0f)); // Розмір кнопки
    WinButton.setPosition(850, 725); // Позиція кнопки
    WinButton.setFillColor(Color(200, 200, 200)); // Колір кнопки

    // Створення тексту для кнопки "Вийти"
    Text WinText("Exit", font, 24);
    WinText.setFillColor(Color::Black);
    FloatRect WinTextBounds = WinText.getLocalBounds();
    WinText.setOrigin(WinTextBounds.left + WinTextBounds.width / 2.0f, WinTextBounds.top + WinTextBounds.height / 2.0f); // Центрування тексту
    WinText.setPosition(WinButton.getPosition().x + WinButton.getSize().x / 2.0f, WinButton.getPosition().y + WinButton.getSize().y / 2.0f);


    // Завантаження зображення заднього фону
    Texture LoseTexture;
    if (!LoseTexture.loadFromFile("C:/Users/Asus/Desktop/KP_Test/KP_Test/image/background3.jpg")) {
        return EXIT_FAILURE;
    }
    Sprite LoseSprite(LoseTexture);
    LoseSprite.setScale(static_cast<float>(window.getSize().x) / LoseTexture.getSize().x, static_cast<float>(window.getSize().y) / LoseTexture.getSize().y);

    // Створення кнопки "Вийти"
    RectangleShape LoseButton(Vector2f(100.0f, 50.0f)); // Розмір кнопки
    LoseButton.setPosition(850, 725); // Позиція кнопки
    LoseButton.setFillColor(Color(200, 200, 200)); // Колір кнопки

    // Створення тексту для кнопки "Вийти"
    Text LoseText("Exit", font, 24);
    LoseText.setFillColor(Color::Black);
    FloatRect LoseTextBounds = LoseText.getLocalBounds();
    LoseText.setOrigin(LoseTextBounds.left + LoseTextBounds.width / 2.0f, LoseTextBounds.top + LoseTextBounds.height / 2.0f); // Центрування тексту
    LoseText.setPosition(LoseButton.getPosition().x + LoseButton.getSize().x / 2.0f, LoseButton.getPosition().y + LoseButton.getSize().y / 2.0f);



    // Основний цикл гри
    while (window.isOpen()) {
        // Обробка подій
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) {
                window.close();
            }
            // Обробка кліків миші
            if (event.type == Event::MouseButtonPressed) {
                if (event.mouseButton.button == Mouse::Left) {
                    if (rulesButton.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y)) {
                        cout << "Show rules!" << endl;
                        rulesVisible = true; // Показати вікно з правилами
                        startButton.setSize(Vector2f(0.0f, 0.0f));
                        rulesButton.setSize(Vector2f(0.0f, 0.0f));
                        exitButton.setSize(Vector2f(0.0f, 0.0f));
                        menuButton.setSize(Vector2f(0.0f, 0.0f));
                        backButton.setSize(Vector2f(100.0f, 50.0f));
                        startText.setCharacterSize(0);
                        rulesText.setCharacterSize(0);
                        exitText.setCharacterSize(0);
                    }
                    // Перевірка, чи клікнули у межах вікна з правилами
                    else if (backButton.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y)) {
                        cout << "back!" << endl;
                        startButton.setSize(Vector2f(200.0f, 50.0f));
                        rulesButton.setSize(Vector2f(200.0f, 50.0f));
                        exitButton.setSize(Vector2f(100.0f, 50.0f));
                        menuButton.setSize(Vector2f(60.0f, 40.0f));
                        backButton.setSize(Vector2f(0.0f, 0.0f));
                        startText.setCharacterSize(24);
                        rulesText.setCharacterSize(24);
                        exitText.setCharacterSize(24);
                        rulesVisible = false;
                    }
                    // Перевірка, чи клікнули на кнопку "Розпочати гру"
                    else if (startButton.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y)) {
                        cout << "Game start!" << endl;
                        gameStarted = true; // Початок гри
                        // При початку гри зробимо кнопки невидимими
                        startButton.setSize(Vector2f(0.0f, 0.0f));
                        rulesButton.setSize(Vector2f(0.0f, 0.0f));
                        exitButton.setSize(Vector2f(0.0f, 0.0f));
                        chance = (double)rand() / RAND_MAX;
                    }
                    ///////////////////////////////////////////////////////////////////////////
                    else if (Brain.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y) && coinsCount >= 30) {
                        cout << "Investment Allocator\n";
                        std::vector<float> sequence;
                        for (int i = 0; i <= coinsCount; i += coinsCount/5) {
                            sequence.push_back(i);
                        }
                        InvestmentAllocator allocator(coinsCount, 5, 10, 20, 7, 12, 27);
                        allocator.createMatrix(sequence, 7, 12, 27);
                        const auto& matrix = allocator.getMatrix();
                        // Виведення матриці 4x6
                        for (const auto& row : matrix) {
                            for (float value : row) {
                                std::cout << value << " ";
                            }
                            std::cout << std::endl;
                        }
                        allocator.createNewMatrix();

                    }
                    else if (ShopGo.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y)) {
                        for (int i = 0; i < plantsPoints.size(); i++)
                        {
                            if (plantsPoints[i].getGrowth() >= 90)
                                switch (plantsPoints[i].getType()) {
                                case PlantData::Type::Tree:
                                    coinsCount += 27;
                                    cout << "selling Tree\n";
                                    plantsPoints[i].setGrowth(0);
                                    break;
                                case PlantData::Type::Flower:
                                    coinsCount += 8;
                                    cout << "selling Flower\n";
                                    plantsPoints[i].setGrowth(0);
                                    break;
                                case PlantData::Type::Bush:
                                    coinsCount += 14;
                                    cout << "selling Bush\n";
                                    plantsPoints[i].setGrowth(0);
                                    break;
                                default:
                                    break;
                                }
                        }
                        coinText.setString(to_string(coinsCount));
                        cout << "Shop\n";
                    }
                    else if (Watering.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y) && coinsCount >= 1) {
                        for (int i = 0; i < plantsPoints.size(); i++)
                        {
                            plantsPoints[i].increaseGrowth(8);
                            plantsPoints[i].increaseWaterLevel(15);
                        }
                        coinsCount -= 1;
                        coinText.setString(to_string(coinsCount));
                        cout << "Watering\n";
                    }
///////////////////////////////////////////////////////////////////////////
                    // Перевірка, чи клікнули на рослину для посадки
                    else if (roseButton.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y) && coinsCount >= 5) {
                        currentPlant = new Flower(FlowerType::Rose);
                        plantingMode = true;
                        coinsCount -= 5;
                        coinText.setString(to_string(coinsCount));
                        chance = (double)rand() / RAND_MAX;
                        cout << "planting rose\n";
                    }
///////////////////////////////////////////////////////////////////////////
                    else if (pinkTulipButton.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y) && coinsCount >= 5) {
                        currentPlant = new Flower(FlowerType::PinkTulip);
                        plantingMode = true;
                        coinsCount -= 5;
                        coinText.setString(to_string(coinsCount));
                        chance = (double)rand() / RAND_MAX;
                        cout << "planting pink Tulip\n";
                    }
                    else if (redTulipButton.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y) && coinsCount >= 5) {
                        currentPlant = new Flower(FlowerType::RedTulip);
                        plantingMode = true;
                        coinsCount -= 5;
                        coinText.setString(to_string(coinsCount));
                        chance = (double)rand() / RAND_MAX;
                        cout << "planting red Tulip\n";
                    }
                    else if (WhiteDaisyButton.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y) && coinsCount >= 5) {
                        currentPlant = new Flower(FlowerType::Daisy);
                        plantingMode = true;
                        coinsCount -= 5;
                        coinText.setString(to_string(coinsCount));
                        chance = (double)rand() / RAND_MAX;
                        cout << "planting White Daisy\n";
                    }
                    else if (VioletButton.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y) && coinsCount >= 5) {
                        currentPlant = new Flower(FlowerType::Violet);
                        plantingMode = true;
                        coinsCount -= 5;
                        coinText.setString(to_string(coinsCount));
                        chance = (double)rand() / RAND_MAX;
                        cout << "planting Violet\n";
                    }
                    else if (BlueVioletButton.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y) && coinsCount >= 5) {
                        currentPlant = new Flower(FlowerType::BlueViolet);
                        plantingMode = true;
                        coinsCount -= 5;
                        coinText.setString(to_string(coinsCount));
                        chance = (double)rand() / RAND_MAX;
                        cout << "planting Blue Violet\n";
                    }
                    else if (Bush1Button.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y) && coinsCount >= 10) {
                        currentPlant = new Bush(BushType::Bush1);
                        plantingMode = true;
                        coinsCount -= 10;
                        coinText.setString(to_string(coinsCount));
                        chance = (double)rand() / RAND_MAX;
                        cout << "planting Bush1\n";
                    }
                    else if (Bush2Button.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y) && coinsCount >= 10) {
                        currentPlant = new Bush(BushType::Bush2);
                        plantingMode = true;
                        coinsCount -= 10;
                        coinText.setString(to_string(coinsCount));
                        chance = (double)rand() / RAND_MAX;
                        cout << "planting Bush2\n";
                    }
                    else if (Bush3Button.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y) && coinsCount >= 10) {
                        currentPlant = new Bush(BushType::Bush3);
                        plantingMode = true;
                        coinsCount -= 10;
                        coinText.setString(to_string(coinsCount));
                        chance = (double)rand() / RAND_MAX;
                        cout << "planting Bush3\n";
                    }
                    else if (Bush4Button.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y) && coinsCount >= 10) {
                        currentPlant = new Bush(BushType::Bush4);
                        plantingMode = true;
                        coinsCount -= 10;
                        coinText.setString(to_string(coinsCount));
                        chance = (double)rand() / RAND_MAX;
                        cout << "planting Bush4\n";
                    }
                    else if (OakButton.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y) && coinsCount >= 20) {
                        currentPlant = new Tree(TreeType::Oak);
                        plantingMode = true;
                        coinsCount -= 20;
                        coinText.setString(to_string(coinsCount));
                        IsTree = true;
                        chance = (double)rand() / RAND_MAX;
                        cout << "planting Oak\n";
                    }
                    else if (BirchButton.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y) && coinsCount >= 20) {
                        currentPlant = new Tree(TreeType::Birch);
                        plantingMode = true;
                        coinsCount -= 20;
                        coinText.setString(to_string(coinsCount));
                        IsTree = true;
                        chance = (double)rand() / RAND_MAX;
                        cout << "planting Birch\n";
                    }
                    else if (CherryButton.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y) && coinsCount >= 20) {
                        currentPlant = new Tree(TreeType::Cherry);
                        plantingMode = true;
                        coinsCount -= 20;
                        coinText.setString(to_string(coinsCount));
                        IsTree = true;
                        chance = (double)rand() / RAND_MAX;
                        cout << "planting Cherry\n";
                    }
                    else if (LindenButton.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y) && coinsCount >= 20) {
                        currentPlant = new Tree(TreeType::Linden);
                        plantingMode = true;
                        coinsCount -= 20;
                        coinText.setString(to_string(coinsCount));
                        IsTree = true;
                        chance = (double)rand() / RAND_MAX;
                        cout << "planting Linden\n";
                    }
/////////////////////////////////////////////////////////////////////////
                    else if (plantingMode && currentPlant != nullptr) {
                    Vector2f plantPosition(event.mouseButton.x, event.mouseButton.y);
                    if (plantPosition.x >= 200 && plantPosition.x <= 850 &&
                        plantPosition.y >= 100 && plantPosition.y <= 750) {

                        int col = (plantPosition.x - gameField.getPosition().x) / (gameField.getWidth() / gameField.getCols());
                        int row = (plantPosition.y - gameField.getPosition().y) / (gameField.getHeight() / gameField.getRows());

                        PlantData::Type plantType;

                        if (IsTree) {
                            if (row >= 1 && row < gameField.getRows() - 1 && col >= 1 && col < gameField.getCols() - 1 &&
                                gameField.canPlaceTree(row, col)) {
                                gameField.plantTreeAtCell(row, col, *currentPlant);

                                // Встановлення типу дерева
                                plantType = PlantData::Type::Tree;

                                // Створення об'єкта PlantData
                                PlantData newPlant(plantType, plantPosition, 100, 0);
                                plantsPoints.push_back(newPlant);

                                currentPlant = nullptr;
                                plantingMode = false;
                                IsTree = false;
                            }
                        }
                        else {
                            if (row >= 0 && row < gameField.getRows() && col >= 0 && col < gameField.getCols() &&
                                !gameField.isCellOccupied(row, col)) {
                                gameField.plantAtCell(row, col, *currentPlant);

                                // Визначення типу рослини
                                if (dynamic_cast<Flower*>(currentPlant)) {
                                    plantType = PlantData::Type::Flower;
                                }
                                else {
                                    plantType = PlantData::Type::Bush;
                                }

                                // Створення об'єкта PlantData
                                PlantData newPlant(plantType, plantPosition, 100, 0);
                                plantsPoints.push_back(newPlant);

                                currentPlant = nullptr;
                                plantingMode = false;
                            }
                        }
                    }
                    if (chance <= 0.8) {
                        // Генерація хвороби

                        double chance2 = (double)rand() / RAND_MAX;
                        if (chance2 <= 0.6) {
                            // Знешкодження хвороби
                            disease.setPosition(712.0f, 30.0f);
                            diseaseWater.setPosition(562.0f, 30.0f);
                            coinsCount -= 2;
                            coinText.setString(to_string(coinsCount));
                            cout << "We were able to fight off diseases and drought";
                        }
                        else  if (chance2 > 0.6 && chance2 <0.8) {
                            // Знизити рівень води(посуха)
                            diseaseWater.generateDisease(200, 850, 100, 750);
                            for (int i = 0; i < plantsPoints.size(); i++)
                            {
                                plantsPoints[i].decreaseWaterLevel(50);
                            }
                            cout << "Drought in the field";
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                        }
                        else {
                            disease.generateDisease(200, 850, 100, 750);
                            int i = 1;
                            // Видалення рослин у заданій області
                            for (auto& plant : plantsPoints) {
                                i++;
                            }
                            coinsCount -= 4  * i;
                            coinText.setString(to_string(coinsCount));
                            cout << "Disease in the field";
                        }
                        chance = 1;
                    }
                    /////////////////////////////////////////////////////////////////////////
                    switch (timeManager.getSeason()) {
                    case Season::Spring:
                        if (timeManager.isDayTime()) {
                            for (int i = 0; i < plantsPoints.size(); i++)
                            {
                                if (plantsPoints[i].getWater() <= 40)
                                    plantsPoints[i].increaseGrowth(4);
                                else if (plantsPoints[i].getWater() > 40 && plantsPoints[i].getWater() <= 80)
                                    plantsPoints[i].increaseGrowth(6);
                                else
                                    plantsPoints[i].increaseGrowth(8);
                                plantsPoints[i].decreaseWaterLevel(8);
                            }
                            cout << "Day ";
                        }
                        else {
                            for (int i = 0; i < plantsPoints.size(); i++)
                            {
                                if (plantsPoints[i].getWater() <= 40)
                                    plantsPoints[i].increaseGrowth(1);
                                else if (plantsPoints[i].getWater() > 40 && plantsPoints[i].getWater() <= 80)
                                    plantsPoints[i].increaseGrowth(2);
                                else
                                    plantsPoints[i].increaseGrowth(3);
                                plantsPoints[i].decreaseWaterLevel(3);
                            }
                            cout << "Night ";
                        }
                        std::cout << "It's spring.\n";
                        break;
                    case Season::Summer:
                        if (timeManager.isDayTime()) {
                            for (int i = 0; i < plantsPoints.size(); i++)
                            {
                                if (plantsPoints[i].getWater() <= 40)
                                    plantsPoints[i].increaseGrowth(4);
                                else if (plantsPoints[i].getWater() > 40 && plantsPoints[i].getWater() <= 80)
                                    plantsPoints[i].increaseGrowth(7);
                                else
                                    plantsPoints[i].increaseGrowth(10);
                                plantsPoints[i].decreaseWaterLevel(12);
                            }
                            cout << "Day ";
                        }
                        else {
                            for (int i = 0; i < plantsPoints.size(); i++)
                            {
                                if (plantsPoints[i].getWater() <= 40)
                                    plantsPoints[i].increaseGrowth(3);
                                else if (plantsPoints[i].getWater() > 40 && plantsPoints[i].getWater() <= 80)
                                    plantsPoints[i].increaseGrowth(4);
                                else
                                    plantsPoints[i].increaseGrowth(5);
                                plantsPoints[i].decreaseWaterLevel(5);
                            }
                            cout << "Night ";
                        }
                        std::cout << "It's summer.\n";
                        break;
                    case Season::Autumn:
                        if (timeManager.isDayTime()) {
                            for (int i = 0; i < plantsPoints.size(); i++)
                            {
                                if (plantsPoints[i].getWater() <= 40)
                                    plantsPoints[i].increaseGrowth(4);
                                else if (plantsPoints[i].getWater() > 40 && plantsPoints[i].getWater() <= 80)
                                    plantsPoints[i].increaseGrowth(5);
                                else
                                    plantsPoints[i].increaseGrowth(6);
                                plantsPoints[i].decreaseWaterLevel(7);
                            }
                            cout << "Day ";
                        }
                        else {
                            for (int i = 0; i < plantsPoints.size(); i++)
                            {
                                if (plantsPoints[i].getWater() <= 40)
                                    plantsPoints[i].increaseGrowth(1);
                                else if (plantsPoints[i].getWater() > 40 && plantsPoints[i].getWater() <= 80)
                                    plantsPoints[i].increaseGrowth(1);
                                else
                                    plantsPoints[i].increaseGrowth(1);
                                plantsPoints[i].decreaseWaterLevel(3);
                            }
                            cout << "Night ";
                        }
                        std::cout << "It's autumn.\n";
                        break;
                    case Season::Winter:
                        if (timeManager.isDayTime()) {
                            for (int i = 0; i < plantsPoints.size(); i++)
                            {
                                if (plantsPoints[i].getWater() <= 40)
                                    plantsPoints[i].increaseGrowth(1);
                                else if (plantsPoints[i].getWater() > 40 && plantsPoints[i].getWater() <= 80)
                                    plantsPoints[i].increaseGrowth(1);
                                else
                                    plantsPoints[i].increaseGrowth(2);
                                plantsPoints[i].decreaseWaterLevel(1);
                            }
                            cout << "Day ";
                        }
                        else {
                            for (int i = 0; i < plantsPoints.size(); i++)
                            {
                                if (plantsPoints[i].getWater() <= 40)
                                    plantsPoints[i].increaseGrowth(1);
                                else if (plantsPoints[i].getWater() > 40 && plantsPoints[i].getWater() <= 80)
                                    plantsPoints[i].increaseGrowth(1);
                                else
                                    plantsPoints[i].increaseGrowth(1);
                                plantsPoints[i].decreaseWaterLevel(0);
                            }
                            cout << "Night ";
                        }
                        std::cout << "It's winter.\n";
                        break;
                    }
}
/////////////////////////////////////////////////////////////////////////
                    // Перевірка, чи клікнули на кнопку "Вийти"
                    else if (exitButton.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y)) {
                        cout << "Exit game!" << endl;
                        window.close();
                    }
                    // Перевірка, чи клікнули на кнопку "Меню"
                    else if (menuButton.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y)) {
                        // Показати або приховати вікно меню
                        cout << "Menu!" << endl;
                        menuVisible = !menuVisible; // Змінити стан видимості вікна меню
                    }
                    // Перевірка, чи клікнули в межі вікна меню
                    else if (menuVisible && (menuWindow.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y))) {
                        // Перевірка, чи клікнули на кнопку "Continue"
                        if (continueText.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y)) {
                            cout << "Continue game!" << endl;
                            menuVisible = !menuVisible; // Змінити стан видимості вікна меню
                        }
                        // Перевірка, чи клікнули на кнопку "Quit"
                        else if (quitText.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y)) {
                            cout << "Quit game!" << endl;
                            window.close(); // Закрити вікно
                        }
                    }
                    // При натисканні на будь-яку область екрану, якщо вікно меню було відкрите, воно буде закрито
                    else if (menuVisible) {
                        menuVisible = false;
                    }
                }
            }
        }

        // Оновлення спрайтів для дня/ночі та сезонів
        dayNightIconSprite.setTexture(timeManager.getDayNightIcon());
        seasonIconSprite.setTexture(timeManager.getSeasonIcon());
        dayNightIconSprite.setPosition(40, 680);
        seasonIconSprite.setPosition(40, 540);

        // Очищення вікна
        window.clear(Color::Black);

        // Відображення відповідного заднього фону
        if (gameStarted) {
            menuButton.setSize(Vector2f(80.0f, 40.0f));
            Brain.setSize(Vector2f(60, 60));
            ShopGo.setSize(Vector2f(60, 60));
            Watering.setSize(Vector2f(50, 50));
            roseButton.setSize(Vector2f(50, 50));
            pinkTulipButton.setSize(Vector2f(50, 50));
            redTulipButton.setSize(Vector2f(50, 50));
            WhiteDaisyButton.setSize(Vector2f(50, 50));
            VioletButton.setSize(Vector2f(50, 50));
            BlueVioletButton.setSize(Vector2f(50, 50));
            Bush1Button.setSize(Vector2f(50, 50));
            Bush2Button.setSize(Vector2f(50, 50));
            Bush3Button.setSize(Vector2f(50, 50));
            Bush4Button.setSize(Vector2f(50, 50));
            OakButton.setSize(Vector2f(50, 50));
            BirchButton.setSize(Vector2f(50, 50));
            CherryButton.setSize(Vector2f(50, 50));
            LindenButton.setSize(Vector2f(50, 50));
            window.draw(background_1);
            window.draw(menuButton);
            window.draw(menuText);
            window.draw(menuDNS);
            window.draw(menuSeasonText);
            window.draw(menuDayNightText);
            window.draw(menuСoin);
            window.draw(coinText);
            window.draw(menuShop);
            window.draw(menuDW);
            window.draw(menuDWText);
            // Малюємо всі монети
            for (auto& coin : coins) {
                coin.draw(window);
            }
            // Відображення всіх текстових об'єктів
            for (const auto& text : menuShopTexts) {
                window.draw(text);
            }
            gameField.draw(window);// Відображення ігрового поля
            if (menuVisible) {
                window.draw(menuWindow); // Відобразити вікно меню
                window.draw(continueText); // Відобразити текст "Продовжити гру"
                window.draw(quitText); // Відобразити текст "Завершити гру"
            }
            // Відображення рослин
            for (auto plant : plants) {
                window.draw(plant->getSprite());
            }
            // Відображення іконок дня/ночі та сезонів
            window.draw(dayNightIconSprite);
            window.draw(seasonIconSprite);
            window.draw(diseaseSprite);
            window.draw(waterSprite);
            window.draw(disease.getSprite());
            window.draw(diseaseWater.getSprite());
            window.draw(menuShopGo);
            window.draw(ShopSprite);
            window.draw(menuBrain);
            window.draw(BrainSprite);
        }
        else {
            window.draw(background);
        }

        // Відображення вікна з правилами, якщо воно видиме
        if (rulesVisible) {
            window.draw(rulesWindow);
            window.draw(rulesWindowText);
            window.draw(backButton);
            window.draw(backText);
            window.draw(rulesSprite);
        }

        if (coinsCount >= 1000) {
            window.draw(WinSprite);
            window.draw(WinButton);
            window.draw(WinText);
            exitButton.setSize(Vector2f(100.0f, 50.0f));
            backButton.setSize(Vector2f(0.0f, 0.0f));
            startButton.setSize(Vector2f(0.0f, 0.0f));
            rulesButton.setSize(Vector2f(0.0f, 0.0f));
            menuButton.setSize(Vector2f(0.0f, 0.0f));
            Brain.setSize(Vector2f(0.0f, 0.0f));
            ShopGo.setSize(Vector2f(0.0f, 0.0f));
            Watering.setSize(Vector2f(0.0f, 0.0f));
            roseButton.setSize(Vector2f(0.0f, 0.0f));
            pinkTulipButton.setSize(Vector2f(0.0f, 0.0f));
            redTulipButton.setSize(Vector2f(0.0f, 0.0f));
            WhiteDaisyButton.setSize(Vector2f(0.0f, 0.0f));
            VioletButton.setSize(Vector2f(0.0f, 0.0f));
            BlueVioletButton.setSize(Vector2f(0.0f, 0.0f));
            Bush1Button.setSize(Vector2f(0.0f, 0.0f));
            Bush2Button.setSize(Vector2f(0.0f, 0.0f));
            Bush3Button.setSize(Vector2f(0.0f, 0.0f));
            Bush4Button.setSize(Vector2f(0.0f, 0.0f));
            OakButton.setSize(Vector2f(0.0f, 0.0f));
            BirchButton.setSize(Vector2f(0.0f, 0.0f));
            CherryButton.setSize(Vector2f(0.0f, 0.0f));
            LindenButton.setSize(Vector2f(0.0f, 0.0f));
        }

        if (coinsCount <= -1) {
            window.draw(LoseSprite);
            window.draw(LoseButton);
            window.draw(LoseText);
            exitButton.setSize(Vector2f(100.0f, 50.0f));
            backButton.setSize(Vector2f(0.0f, 0.0f));
            startButton.setSize(Vector2f(0.0f, 0.0f));
            rulesButton.setSize(Vector2f(0.0f, 0.0f));
            menuButton.setSize(Vector2f(0.0f, 0.0f));
            Brain.setSize(Vector2f(0.0f, 0.0f));
            ShopGo.setSize(Vector2f(0.0f, 0.0f));
            Watering.setSize(Vector2f(0.0f, 0.0f));
            roseButton.setSize(Vector2f(0.0f, 0.0f));
            pinkTulipButton.setSize(Vector2f(0.0f, 0.0f));
            redTulipButton.setSize(Vector2f(0.0f, 0.0f));
            WhiteDaisyButton.setSize(Vector2f(0.0f, 0.0f));
            VioletButton.setSize(Vector2f(0.0f, 0.0f));
            BlueVioletButton.setSize(Vector2f(0.0f, 0.0f));
            Bush1Button.setSize(Vector2f(0.0f, 0.0f));
            Bush2Button.setSize(Vector2f(0.0f, 0.0f));
            Bush3Button.setSize(Vector2f(0.0f, 0.0f));
            Bush4Button.setSize(Vector2f(0.0f, 0.0f));
            OakButton.setSize(Vector2f(0.0f, 0.0f));
            BirchButton.setSize(Vector2f(0.0f, 0.0f));
            CherryButton.setSize(Vector2f(0.0f, 0.0f));
            LindenButton.setSize(Vector2f(0.0f, 0.0f));
        }

        // Відображення кнопок на початковому екрані
        if (!gameStarted) {
            window.draw(startButton);
            window.draw(startText);
            window.draw(rulesButton);
            window.draw(rulesText);
            window.draw(exitButton);
            exitButton.setSize(Vector2f(100.0f, 50.0f));
            menuButton.setSize(Vector2f(0.0f, 0.0f));
            Brain.setSize(Vector2f(0.0f, 0.0f));
            ShopGo.setSize(Vector2f(0.0f, 0.0f));
            Watering.setSize(Vector2f(0.0f, 0.0f));
            roseButton.setSize(Vector2f(0.0f, 0.0f));
            pinkTulipButton.setSize(Vector2f(0.0f, 0.0f));
            redTulipButton.setSize(Vector2f(0.0f, 0.0f));
            WhiteDaisyButton.setSize(Vector2f(0.0f, 0.0f));
            VioletButton.setSize(Vector2f(0.0f, 0.0f));
            BlueVioletButton.setSize(Vector2f(0.0f, 0.0f));
            Bush1Button.setSize(Vector2f(0.0f, 0.0f));
            Bush2Button.setSize(Vector2f(0.0f, 0.0f));
            Bush3Button.setSize(Vector2f(0.0f, 0.0f));
            Bush4Button.setSize(Vector2f(0.0f, 0.0f));
            OakButton.setSize(Vector2f(0.0f, 0.0f));
            BirchButton.setSize(Vector2f(0.0f, 0.0f));
            CherryButton.setSize(Vector2f(0.0f, 0.0f));
            LindenButton.setSize(Vector2f(0.0f, 0.0f));
            window.draw(exitText);
        }

        // Відображення вікна
        window.display();
    }

    // Очищення пам'яті
    for (auto plant : plants) {
        delete plant;
    }

    return 0;
}
