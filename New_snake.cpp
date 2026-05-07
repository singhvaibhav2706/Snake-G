// Snake Game in C++ using SFML 3.x

#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <string>

using namespace sf;
using namespace std;

const int WIDTH = 800;
const int HEIGHT = 600;
const int SIZE = 20;
const int MAX_LENGTH = 1000;

int snakeX[MAX_LENGTH];
int snakeY[MAX_LENGTH];
int snakeLength = 5;

int foodX;
int foodY;

int dirX = 1;
int dirY = 0;

int score = 0;
int highScore = 0;

float delay = 0.1f;

void loadHighScore()
{
    ifstream file("highscore.txt");
    if (file.is_open())
    {
        file >> highScore;
        file.close();
    }
    else
    {
        highScore = 0;
    }
}

void saveHighScore()
{
    ofstream file("highscore.txt");
    if (file.is_open())
    {
        file << highScore;
        file.close();
    }
}

void generateFood()
{
    foodX = rand() % (WIDTH / SIZE);
    foodY = rand() % (HEIGHT / SIZE);
}

void moveSnake()
{
    for (int i = snakeLength - 1; i > 0; i--)
    {
        snakeX[i] = snakeX[i - 1];
        snakeY[i] = snakeY[i - 1];
    }
    snakeX[0] += dirX;
    snakeY[0] += dirY;
}

bool checkCollision()
{
    if (snakeX[0] < 0 || snakeX[0] >= WIDTH / SIZE ||
        snakeY[0] < 0 || snakeY[0] >= HEIGHT / SIZE)
    {
        return true;
    }

    for (int i = 1; i < snakeLength; i++)
    {
        if (snakeX[0] == snakeX[i] && snakeY[0] == snakeY[i])
            return true;
    }

    return false;
}

void resetGame()
{
    if (score > highScore)
    {
        highScore = score;
        saveHighScore();
    }

    snakeLength = 5;
    score = 0;
    delay = 0.1f;
    dirX = 1;
    dirY = 0;

    for (int i = 0; i < snakeLength; i++)
    {
        snakeX[i] = 10 - i;
        snakeY[i] = 10;
    }
}

int main()
{
    srand(time(0));

    // SFML 3.x: VideoMode takes Vector2u
    RenderWindow window(VideoMode({(unsigned int)WIDTH, (unsigned int)HEIGHT}), "Snake Game");

    loadHighScore();

    for (int i = 0; i < snakeLength; i++)
    {
        snakeX[i] = 10 - i;
        snakeY[i] = 10;
    }

    generateFood();

    RectangleShape rectangle(Vector2f(SIZE - 2, SIZE - 2));

    // SFML 3.x: Font loaded with openFromFile
    Font font;
    if (!font.openFromFile("arial.ttf"))
    {
        cout << "Font file not found! Score won't display." << endl;
    }

    // SFML 3.x: Text requires font in constructor
    Text scoreText(font, "", 24);
    scoreText.setFillColor(Color::White);

    Clock clock;
    float timer = 0;

    while (window.isOpen())
    {
        float time = clock.restart().asSeconds();
        timer += time;

        // SFML 3.x: New event handling with pollEvent()
        while (auto event = window.pollEvent())
        {
            if (event->is<Event::Closed>())
            {
                window.close();
            }
        }

        // SFML 3.x: Keyboard uses Key::
        if (Keyboard::isKeyPressed(Keyboard::Key::Up) && dirY != 1)
        {
            dirX = 0;
            dirY = -1;
        }

        if (Keyboard::isKeyPressed(Keyboard::Key::Down) && dirY != -1)
        {
            dirX = 0;
            dirY = 1;
        }

        if (Keyboard::isKeyPressed(Keyboard::Key::Left) && dirX != 1)
        {
            dirX = -1;
            dirY = 0;
        }

        if (Keyboard::isKeyPressed(Keyboard::Key::Right) && dirX != -1)
        {
            dirX = 1;
            dirY = 0;
        }

        if (timer > delay)
        {
            timer = 0;
            moveSnake();

            if (snakeX[0] == foodX && snakeY[0] == foodY)
            {
                snakeLength++;
                score++;

                if (delay > 0.03f)
                    delay -= 0.002f;

                generateFood();
            }

            if (checkCollision())
            {
                resetGame();
            }
        }

        window.clear(Color::Black);

        // Draw snake
        for (int i = 0; i < snakeLength; i++)
        {
            // SFML 3.x: setPosition takes Vector2f
            rectangle.setPosition(Vector2f(snakeX[i] * SIZE, snakeY[i] * SIZE));
            rectangle.setFillColor(Color::Green);
            window.draw(rectangle);
        }

        // Draw food
        rectangle.setPosition(Vector2f(foodX * SIZE, foodY * SIZE));
        rectangle.setFillColor(Color::Red);
        window.draw(rectangle);

        // Draw score
        scoreText.setString("Score: " + to_string(score) +
                            "   High Score: " + to_string(highScore));
        scoreText.setPosition(Vector2f(10, 10));
        window.draw(scoreText);

        window.display();
    }

    return 0;
}