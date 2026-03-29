// PiApprox.cpp : This file contains the 'main' function. Program execution begins and ends there.
#include <iostream>
#include <string>
#include <vector>
#include "SFML/Graphics.hpp"

#define CIR_DIFF 2
#define INT_DIFF 25
using namespace std;

int INTERVAL = 75;
const int MIN_INT = 25, MAX_INT = 125;
int circle_points, square_points;
double pi;

void renderFrame(sf::RenderWindow& window, sf::CircleShape& circle, sf::CircleShape& dot, vector<sf::Vector2f>& dots, sf::Text& text) {
    window.clear();
    window.draw(circle);

    for (sf::Vector2f& pos : dots) {
        dot.setPosition(sf::Vector2f(2 * pos.x * circle.getRadius(), 2 * pos.y * circle.getRadius()));
        window.draw(dot);
    }
    std::string stats = "Circle Points: " + to_string(circle_points) + "\nTotal Points: " + to_string(square_points) + "\nPi: " + to_string(pi);
    text.setPosition(sf::Vector2f(20, 710));
    text.setString(stats);
    window.draw(text);

    std::string instr = "# Points: " + to_string(INTERVAL) + "\nChange: Up/Down Arrow\nRun: Enter";
    text.setString(instr);
    text.setPosition(sf::Vector2f(350, 710));
    window.draw(text);

    window.display();
}

void GenerateDots(vector<sf::Vector2f>& dots, sf::RenderWindow& window, sf::CircleShape& circle, sf::CircleShape& dot, sf::Text& text) {
    dots.clear();
    int interval, i;
    double rand_x, rand_y, origin_dist;

    circle_points = 0, square_points = 0;

    for (i = 0; i < (INTERVAL * INTERVAL); i++) {
        rand_x = double(rand() % (INTERVAL + 1)) / INTERVAL;
        rand_y = double(rand() % (INTERVAL + 1)) / INTERVAL;

        origin_dist = rand_x * rand_x + rand_y * rand_y;
        dots.push_back(sf::Vector2f(rand_x, rand_y));

        if (origin_dist <= 1) {
            circle_points++;
        }
        square_points++;

        if (square_points % 100 == 0)
            renderFrame(window, circle, dot, dots, text);

        pi = double(4.0 * circle_points) / square_points;
    }
}

int main()
{
    sf::RenderWindow window(sf::VideoMode(700, 800), "Pi Approximation");
    sf::CircleShape circle(350 - CIR_DIFF);
    sf::CircleShape dot(2);
    dot.setFillColor(sf::Color::Red);
    circle.setFillColor(sf::Color::Transparent);
    circle.setOutlineColor(sf::Color::Green);
    circle.setOutlineThickness(3);
    circle.setPointCount(64);
    window.setFramerateLimit(60);
    circle.setPosition(sf::Vector2f(CIR_DIFF, CIR_DIFF));

    srand(time(NULL));
    vector<sf::Vector2f> dots;

    sf::Text text;
    sf::Font font;
    if (!font.loadFromFile("Minecraft.ttf")) {
        cout << "Error: Font failed to load." << endl;
    }
    text.setFillColor(sf::Color::White);
    text.setCharacterSize(25);
    text.setFont(font);

    while (window.isOpen()) {
        sf::Event ev;
        while (window.pollEvent(ev)) {
            if (ev.type == sf::Event::Closed) {
                window.close();
            }
            if (ev.type == sf::Event::KeyPressed) {
                if (ev.key.code == sf::Keyboard::Enter) {
                    GenerateDots(dots, window, circle, dot, text);
                }
                else if (ev.key.code == sf::Keyboard::Up) {
                    if (INTERVAL < MAX_INT) {
                        INTERVAL += INT_DIFF;
                    }
                }
                else if (ev.key.code == sf::Keyboard::Down) {
                    if (INTERVAL > MIN_INT) {
                        INTERVAL -= INT_DIFF;
                    }
                }
                else if (ev.key.code == sf::Keyboard::Escape) {
                    window.close();
                }
            }
        }

        renderFrame(window, circle, dot, dots, text);
    }

    return 0;
}