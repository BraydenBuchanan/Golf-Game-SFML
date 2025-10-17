#include "Walls.hpp"

Walls::Walls(sf::Vector2f size, sf::Vector2f pos, sf::Color color) {
	walls.setSize(size);
	walls.setPosition(pos);
	walls.setFillColor(color);
	walls.setOrigin(walls.getSize() / 2.f);

	wallTexture = std::make_unique<sf::Texture>();
	wallTexture->loadFromFile(assets.GROUND_TEXTURE);
	walls.setTexture(wallTexture.get());
}

void Walls::Draw(sf::RenderWindow& window) {
	window.draw(walls);
}