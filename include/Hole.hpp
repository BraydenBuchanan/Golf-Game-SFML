#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <chrono>
#include <thread>
#include <memory>

#include "Ball.hpp"
#include "Assets.hpp"

#define WIDTH 500.f
#define HEIGHT 500.f

using namespace std::chrono_literals;

class Hole {
public:
	Hole(Ball& ball);

	bool isGolfBallInHole(Ball& ball) { return hole.getGlobalBounds().contains(ball.GetPosition()); }

	void updateStage();
	void whenInHole(Ball& ball);
	void Draw(sf::RenderWindow& window);
public:
	unsigned int stage;
private:
	sf::CircleShape hole;
	float radius;

	sf::CircleShape outer;
	std::unique_ptr<sf::Texture> outerTexture;

	bool isInHole;
private:
	Assets assets;
};