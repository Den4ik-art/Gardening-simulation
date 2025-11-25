#include <iostream>
#include "TimeManager.h"
#include <thread>
#include <cstdlib>
#include <ctime>

    TimeManager::TimeManager() : isDay(true), currentSeason(Season::Spring) {
        loadIcons();
    }

    void TimeManager::startTimer() {
        std::thread dayNightThread([this]() {
            while (true) {
                std::this_thread::sleep_for(std::chrono::seconds(20)); // Зміна дня та ночі кожні 20 секунд
                toggleDayNight();
            }
            });
        dayNightThread.detach(); // Відокремлюємо потік dayNightThread

        std::thread seasonThread([this]() {
            while (true) {
                std::this_thread::sleep_for(std::chrono::minutes(2)); // Зміна сезону кожні 2 хвилини
                changeSeason();
            }
            });
        seasonThread.detach(); // Відокремлюємо потік seasonThread
    }

    void TimeManager::toggleDayNight() {
        isDay = !isDay;
    }

    bool TimeManager::isDayTime() const {
        return isDay;
    }

    void TimeManager::changeSeason() {
        int nextSeason = static_cast<int>(currentSeason) + 1;
        if (nextSeason > 3) {
            nextSeason = 0;
        }
        currentSeason = static_cast<Season>(nextSeason);
    }

    Season TimeManager::getSeason() const {
        return currentSeason;
    }

    sf::Texture& TimeManager::getDayNightIcon() {
        if (isDay) {
            return dayIcon;
        }
        else {
            return nightIcon;
        }
    }

    sf::Texture& TimeManager::getSeasonIcon() {
        return seasonIcons[static_cast<int>(currentSeason)];
    }

    void TimeManager::loadIcons() {
        // Load day and night icons
        if (!dayIcon.loadFromFile("C:/Users/Asus/Desktop/KP_Test/KP_Test/image/day_icon.png")) {
            throw std::runtime_error("Failed to load day icon");
        }
        if (!nightIcon.loadFromFile("C:/Users/Asus/Desktop/KP_Test/KP_Test/image/night_icon.png")) {
            throw std::runtime_error("Failed to load night icon");
        }

        // Load season icons
        if (!seasonIcons[0].loadFromFile("C:/Users/Asus/Desktop/KP_Test/KP_Test/image/spring_icon.png")) {
            throw std::runtime_error("Failed to load spring icon");
        }
        if (!seasonIcons[1].loadFromFile("C:/Users/Asus/Desktop/KP_Test/KP_Test/image/summer_icon.png")) {
            throw std::runtime_error("Failed to load summer icon");
        }
        if (!seasonIcons[2].loadFromFile("C:/Users/Asus/Desktop/KP_Test/KP_Test/image/autumn_icon.png")) {
            throw std::runtime_error("Failed to load autumn icon");
        }
        if (!seasonIcons[3].loadFromFile("C:/Users/Asus/Desktop/KP_Test/KP_Test/image/winter_icon.png")) {
            throw std::runtime_error("Failed to load winter icon");
        }
    }