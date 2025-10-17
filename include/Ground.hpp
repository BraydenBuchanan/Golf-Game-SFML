#pragma once
#include <SFML/Graphics.hpp>
#include <memory>

#include "Assets.hpp"

#define WIDTH 500.f
#define HEIGHT 500.f

class Ground {
public:
	Ground();

	void Draw(sf::RenderWindow& window);
private:
	sf::RectangleShape ground;
	std::unique_ptr<sf::Texture> groundTexture;
private:
	Assets assets;
};