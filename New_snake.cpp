// Snake Game in C++17 using SFML 3.x

#include <SFML/Graphics.hpp>

#include <cstddef>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>

namespace
{
constexpr int WIDTH = 800;
constexpr int HEIGHT = 600;
constexpr int CELL = 20;
constexpr int COLS = WIDTH / CELL;
constexpr int ROWS = HEIGHT / CELL;

constexpr int START_LENGTH = 5;
constexpr float START_DELAY = 0.1f; // seconds per move
constexpr float MIN_DELAY = 0.03f;  // fastest allowed speed
constexpr float DELAY_STEP = 0.002f;

const char *HIGHSCORE_FILE = "highscore.txt";
} // namespace

class SnakeGame
{
public:
    SnakeGame() : rng(std::random_device{}())
    {
        loadHighScore();
        reset();
    }

    // Remember the player's wish; it is applied on the next move so that two
    // quick key presses can never turn the snake back onto itself.
    void queueDirection(sf::Vector2i d)
    {
        if (d != -dir)
            nextDir = d;
    }

    // Advance the game by one grid step.
    void step()
    {
        dir = nextDir;
        const sf::Vector2i head = body.front() + dir;
        const bool ate = (head == food);

        if (hitsWall(head) || hitsBody(head, ate))
        {
            reset();
            return;
        }

        body.insert(body.begin(), head);
        if (!ate)
        {
            body.pop_back();
            return;
        }

        ++score;
        if (score > highScore)
            highScore = score;
        if (delay > MIN_DELAY)
            delay -= DELAY_STEP;
        placeFood();
    }

    void saveHighScore() const
    {
        std::ofstream file(HIGHSCORE_FILE);
        if (file.is_open())
            file << highScore;
    }

    float stepDelay() const { return delay; }
    int getScore() const { return score; }
    int getHighScore() const { return highScore; }
    sf::Vector2i getFood() const { return food; }
    const std::vector<sf::Vector2i> &getBody() const { return body; }

private:
    std::vector<sf::Vector2i> body; // body[0] is the head
    sf::Vector2i dir{1, 0};
    sf::Vector2i nextDir{1, 0};
    sf::Vector2i food{0, 0};
    int score = 0;
    int highScore = 0;
    float delay = START_DELAY;
    std::mt19937 rng;

    void loadHighScore()
    {
        std::ifstream file(HIGHSCORE_FILE);
        if (!(file >> highScore))
            highScore = 0;
    }

    void reset()
    {
        if (score >= highScore && score > 0)
            highScore = score;
        saveHighScore();

        score = 0;
        delay = START_DELAY;
        dir = nextDir = {1, 0};

        body.clear();
        for (int i = 0; i < START_LENGTH; ++i)
            body.push_back({10 - i, 10});

        placeFood();
    }

    // Pick a random cell that the snake is not occupying.
    void placeFood()
    {
        std::vector<sf::Vector2i> freeCells;
        for (int y = 0; y < ROWS; ++y)
            for (int x = 0; x < COLS; ++x)
            {
                const sf::Vector2i cell{x, y};
                bool taken = false;
                for (const auto &part : body)
                    if (part == cell)
                    {
                        taken = true;
                        break;
                    }
                if (!taken)
                    freeCells.push_back(cell);
            }

        if (freeCells.empty()) // the board is full: the player has won
        {
            reset();
            return;
        }
        std::uniform_int_distribution<std::size_t> pick(0, freeCells.size() - 1);
        food = freeCells[pick(rng)];
    }

    static bool hitsWall(sf::Vector2i p)
    {
        return p.x < 0 || p.x >= COLS || p.y < 0 || p.y >= ROWS;
    }

    // The tail cell is vacated on a normal move, so it is safe to enter.
    bool hitsBody(sf::Vector2i p, bool growing) const
    {
        const std::size_t limit = growing ? body.size() : body.size() - 1;
        for (std::size_t i = 0; i < limit; ++i)
            if (body[i] == p)
                return true;
        return false;
    }
};

int main()
{
    sf::RenderWindow window(sf::VideoMode({static_cast<unsigned int>(WIDTH),
                                           static_cast<unsigned int>(HEIGHT)}),
                            "Snake Game");
    window.setFramerateLimit(120);

    // SFML 3.x: fonts are loaded with openFromFile
    sf::Font font;
    if (!font.openFromFile("arial.ttf"))
    {
        std::cerr << "Font file 'arial.ttf' not found. Place it next to the executable.\n";
        return 1;
    }

    // SFML 3.x: Text requires a font in its constructor
    sf::Text scoreText(font, "", 24);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition({10.f, 10.f});

    sf::RectangleShape cell(sf::Vector2f(CELL - 2, CELL - 2));

    SnakeGame game;
    sf::Clock clock;
    float timer = 0.f;

    while (window.isOpen())
    {
        timer += clock.restart().asSeconds();

        // SFML 3.x: events come from pollEvent() as std::optional
        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                game.saveHighScore();
                window.close();
            }
        }

        using Key = sf::Keyboard::Key;
        if (sf::Keyboard::isKeyPressed(Key::Up))
            game.queueDirection({0, -1});
        if (sf::Keyboard::isKeyPressed(Key::Down))
            game.queueDirection({0, 1});
        if (sf::Keyboard::isKeyPressed(Key::Left))
            game.queueDirection({-1, 0});
        if (sf::Keyboard::isKeyPressed(Key::Right))
            game.queueDirection({1, 0});

        if (timer > game.stepDelay())
        {
            timer = 0.f;
            game.step();
        }

        window.clear(sf::Color::Black);

        cell.setFillColor(sf::Color::Green);
        for (const auto &part : game.getBody())
        {
            cell.setPosition(sf::Vector2f(static_cast<float>(part.x * CELL),
                                          static_cast<float>(part.y * CELL)));
            window.draw(cell);
        }

        cell.setFillColor(sf::Color::Red);
        cell.setPosition(sf::Vector2f(static_cast<float>(game.getFood().x * CELL),
                                      static_cast<float>(game.getFood().y * CELL)));
        window.draw(cell);

        scoreText.setString("Score: " + std::to_string(game.getScore()) +
                            "   High Score: " + std::to_string(game.getHighScore()));
        window.draw(scoreText);

        window.display();
    }

    return 0;
}