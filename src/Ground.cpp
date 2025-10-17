#include "Ground.hpp"

Ground::Ground() {
	ground.setSize(sf::Vector2f(WIDTH, HEIGHT));
	ground.setPosition(WIDTH / 2.f, HEIGHT / 2.f);
	ground.setOrigin(ground.getSize() / 2.f);

	groundTexture = std::make_unique<sf::Texture>();
	groundTexture->loadFromFile(assets.GROUND_TEXTURE);

	ground.setTexture(groundTexture.get());
}

void Ground::Draw(sf::RenderWindow& window) {
	window.draw(ground);
}