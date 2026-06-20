// the snake game
#include <SFML/Graphics.hpp>
#include <vector>
#include <ctime>
#include <string>

using namespace std;
 
enum GameState { START, PLAYING, PAUSED, GAME_OVER };

int main() {
    sf::RenderWindow window(sf::VideoMode({600, 600}), "Snake Game");

    const int size = 20;
    const int width = 30;
    const int height = 30;

    vector<sf::Vector2i> snake;
    int dirX = 1, dirY = 0;

    sf::Vector2i food;

    sf::RectangleShape block(sf::Vector2f(size - 2, size - 2));

    sf::Clock clock;
    float delay = 0.15f;

    int score = 0;
    GameState state = START;

    srand(time(0));

    // FONT
    sf::Font font;
    if (!font.openFromFile("ARIAL.TTF")) {
        return -1; // if font missing
    }

    sf::Text text(font, "", 24);

    // RESET FUNCTION
    auto resetGame = [&]() {
        snake.clear();
        snake.push_back({10, 10});
        dirX = 1; dirY = 0;
        food = {rand() % width, rand() % height};
        score = 0;
        delay = 0.15f;
    };

    resetGame();

    while (window.isOpen()) {

        // ===== EVENTS =====
        while (auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (event->is<sf::Event::KeyPressed>()) {
                auto key = event->getIf<sf::Event::KeyPressed>();

                if (!key) continue;

                // ENTER → Start / Restart
                if (key->code == sf::Keyboard::Key::Enter) {
                    if (state == START || state == GAME_OVER) {
                        state = PLAYING;
                        resetGame();
                    }
                }

                // P → Pause toggle
                if (key->code == sf::Keyboard::Key::P) {
                    if (state == PLAYING)
                        state = PAUSED;
                    else if (state == PAUSED)
                        state = PLAYING;
                }
            }
        }

        // ===== START SCREEN =====
        if (state == START) {
            window.clear();

            text.setString("SNAKE GAME\n\nPress ENTER to Start");
            text.setPosition(sf::Vector2f(120, 250));
            window.draw(text);

            window.display();
            continue;
        }

        // ===== GAME OVER =====
        if (state == GAME_OVER) {
            window.clear();

            text.setString("GAME OVER\nScore: " + to_string(score) +
                           "\nPress ENTER to Restart");
            text.setPosition(sf::Vector2f(100, 250));
            window.draw(text);

            window.display();
            continue;
        }

        // ===== PAUSED =====
        if (state == PAUSED) {
            window.clear();

            text.setString("PAUSED\nPress P to Resume");
            text.setPosition(sf::Vector2f(150, 250));
            window.draw(text);

            window.display();
            continue;
        }

        // ===== PLAYING =====

        // Direction input (real-time)
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) && dirY != 1) {
            dirX = 0; dirY = -1;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) && dirY != -1) {
            dirX = 0; dirY = 1;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) && dirX != 1) {
            dirX = -1; dirY = 0;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) && dirX != -1) {
            dirX = 1; dirY = 0;
        }

        // Movement
        if (clock.getElapsedTime().asSeconds() > delay) {

            for (int i = snake.size() - 1; i > 0; i--) {
                snake[i] = snake[i - 1];
            }

            snake[0].x += dirX;
            snake[0].y += dirY;

            // Wall collision
            if (snake[0].x < 0 || snake[0].x >= width ||
                snake[0].y < 0 || snake[0].y >= height) {
                state = GAME_OVER;
            }

            // Self collision
            for (int i = 1; i < snake.size(); i++) {
                if (snake[0] == snake[i]) {
                    state = GAME_OVER;
                }
            }

            // Eat food
            if (snake[0] == food) {
                snake.push_back(snake.back());
                food = {rand() % width, rand() % height};
                score++;

                // Increase speed
                if (delay > 0.05f)
                    delay -= 0.005f;
            }

            clock.restart();
        }

        // ===== DRAW =====
        window.clear();

        // Snake
        for (int i = 0; i < snake.size(); i++) {
            if (i == 0)
                block.setFillColor(sf::Color::Yellow);
            else
                block.setFillColor(sf::Color(0, 200, 0));

            block.setPosition(sf::Vector2f(snake[i].x * size, snake[i].y * size));
            window.draw(block);
        }

        // Food
        block.setFillColor(sf::Color::Red);
        block.setPosition(sf::Vector2f(food.x * size, food.y * size));
        window.draw(block);

        // Score
        text.setString("Score: " + to_string(score));
        text.setPosition(sf::Vector2f(10, 10));
        window.draw(text);

        window.display();
    }

    return 0;
}
