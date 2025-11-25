#pragma once

#include <SFML/Graphics.hpp>

enum class Season { Spring, Summer, Autumn, Winter };

class TimeManager {
public:
    TimeManager();

    void startTimer();

    void toggleDayNight();

    bool isDayTime() const;

    void changeSeason();

    Season getSeason() const;

    sf::Texture& getDayNightIcon();

    sf::Texture& getSeasonIcon();

private:
    bool isDay;
    Season currentSeason;
    sf::Texture dayIcon;
    sf::Texture nightIcon;
    sf::Texture seasonIcons[4];


    void loadIcons();
};