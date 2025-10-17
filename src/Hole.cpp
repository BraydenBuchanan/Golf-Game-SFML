#include "Hole.hpp"

Hole::Hole(Ball& ball) {
	hole.setRadius(15.f);
	hole.setFillColor(sf::Color::Black);
	hole.setPosition(WIDTH / 2.f, 50.f);
	hole.setOrigin(hole.getRadius(), hole.getRadius());

	outer.setRadius(20.f);
	outer.setPosition(hole.getPosition());
	outer.setOrigin(outer.getRadius(), outer.getRadius());

	outerTexture = std::make_unique<sf::Texture>();
	outerTexture->loadFromFile(assets.HOLE_OUT_TEXTURE);
	outer.setTexture(outerTexture.get());

	radius = 10.f;
	isInHole = false;

	stage = 0;
}

void Hole::whenInHole(Ball& ball) {
	ball.SetRadius(radius);
	ball.setStage(stage);

	if (isGolfBallInHole(ball) && abs(ball.GetVelocity().x) <= 15.f && abs(ball.GetVelocity().y) <= 15.f) {
		ball.stopMovement();
		ball.SetPosition(hole.getPosition());

		for (int i = 0; i < ball.GetRadius(); i++)
			radius -= 0.05f;
	}

	if (radius <= 0.f) {
		isInHole = true;
		radius = 0.f;
	}

	if (isInHole) {
		stage++;
		radius = 10.f;
		isInHole = false;

		std::this_thread::sleep_for(1s);
		ball.reset();
	}

	if (stage > 2)
		stage = 0;
}

void Hole::Draw(sf::RenderWindow& window) {
	window.draw(outer);
	window.draw(hole);
}