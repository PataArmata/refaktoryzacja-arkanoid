#include "Game.h"
#include <iostream>
#include <algorithm> // do std::remove_if

Game::Game()
    : m_window(sf::VideoMode({static_cast<unsigned int>(WIDTH), static_cast<unsigned int>(HEIGHT)}), "Arkanoid test"),
      m_paletka(320.f, 440.f, 100.f, 20.f, 8.f),
      m_pilka(320.f, 300.f, 4.f, -3.f, 8.f)
{
    m_window.setFramerateLimit(60);

    // Inicjalizacja siatki bloków
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;

            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            m_bloki.emplace_back(
                sf::Vector2f(posX, posY),
                sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y),
                L
            );
        }
    }
}

void Game::run() {
    while (m_window.isOpen()) {
        processEvents();
        sf::Time dt = m_deltaClock.restart();
        update(dt);
        render();
    }
}

void Game::processEvents() {
    while (const std::optional event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            m_window.close();
        }
    }
}

void Game::update(sf::Time dt) {
    // 1. Aktualizacja obiektów
    m_paletka.update(WIDTH);
    m_pilka.update(WIDTH, HEIGHT);

    // 2. Kolizja z paletką
    if (m_pilka.collidePaddle(m_paletka)) {
        std::cout << "HIT PADDLE\n";
    }

    // 3. Kolizje z blokami
    for (auto& blok : m_bloki) {
        if (m_pilka.collideBlock(blok)) {
            break;
        }
    }

    // 4. Usuwanie zniszczonych bloków z wektora (zgodnie z punktem 5 zadania)
    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(),
                       [](const Stone& blok) { return blok.isDestroyed(); }),
        m_bloki.end()
    );

    // 5. Warunek porażki / zakończenia gry
    if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT) {
        std::cout << "MISS! KONIEC GRY\n";
        m_window.close();
    }

    // Licznik klatek z debugiem
    m_frameCounter++;
    if (m_frameCounter % 30 == 0) {
        std::cout << "x=" << m_pilka.getX() << " y=" << m_pilka.getY()
                  << " vx=" << m_pilka.getVx() << " vy=" << m_pilka.getVy() << std::endl;
    }
}

void Game::render() {
    m_window.clear(sf::Color(20, 20, 30));

    m_paletka.draw(m_window);
    m_pilka.draw(m_window);

    for (const auto& blok : m_bloki) {
        blok.draw(m_window);
    }

    m_window.display();
}
