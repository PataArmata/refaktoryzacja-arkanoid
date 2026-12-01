#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

class Game {
public:
    Game();
    void run();

private:
    void processEvents();
    void update(sf::Time dt);
    void render();

    // Stałe rozmiaru okna
    static constexpr float WIDTH = 640.f;
    static constexpr float HEIGHT = 480.f;

    // Prywatne pola wymagane w poleceniu
    sf::RenderWindow m_window;
    sf::Clock m_deltaClock;
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;

    int m_frameCounter{0}; // Zachowanie debugowania z Twojego kodu
};
