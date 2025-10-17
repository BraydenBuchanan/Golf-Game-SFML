#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <memory>

#include "Assets.hpp"

#define WIDTH 500.f
#define HEIGHT 500.f

class Walls {
public:
	Walls(sf::Vector2f size, sf::Vector2f pos, sf::Color color);

	void Draw(sf::RenderWindow& window);
	void Move(float dx, float dy) { walls.move(dx, dy); }

	sf::Vector2f GetPosition() { return walls.getPosition(); }
	sf::Vector2f GetSize() { return walls.getSize(); }
private:
	sf::RectangleShape walls;
	std::unique_ptr<sf::Texture> wallTexture;
private:
	Assets assets;
};