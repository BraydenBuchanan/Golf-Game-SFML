#include "Ball.hpp"

Ball::Ball() {
	golfBall.setRadius(10.f);
	golfBall.setFillColor(sf::Color::White);
	golfBall.setOrigin(golfBall.getRadius(), golfBall.getRadius());

	pos = { WIDTH / 2.f, 400.f };
	golfBall.setPosition(pos);

	decreaseVel = false;
	move = false;
	canMove = true;
}

int Ball::setStage(int stageCode) {
	if (stageCode == 0) 
		return 1;

	else if (stageCode == 1) 
		return 2;
	
	else if (stageCode == 2) 
		return 3;

	return 0;
}

void Ball::updateGolfBall(float dt, bool release) {
	if (release) 
		move = true;
	else {
		move = false;
		vel.x = 0.f;
		vel.y = 0.f;
	}
	if (move && canMove) 
		golfBall.move(vel.x, vel.y);
}

void Ball::updateLineTransform(sf::Vector2f pos) {
	sf::Vector2f posVector = pos - lineTransform.getPosition();
	rotationAngle = atan2(-posVector.y, -posVector.x) * 180.f / PI;

	lineTransform.setPosition(golfBall.getPosition());
	lineTransform.setRotation(rotationAngle);
}

void Ball::Move(float dt) {
	if (move) {
		float Radians = rotationAngle * PI / 180.f;

		vel.x += cos(Radians) * moveSpeed * dt;
		vel.y += sin(Radians) * moveSpeed * dt;
	}
}

void Ball::checkCollisionWithWindow(sf::RenderWindow& window) {
    if (golfBall.getPosition().y - golfBall.getRadius() <= 0.f || golfBall.getPosition().y + golfBall.getRadius() >= window.getSize().y) {
        vel.y = -vel.y * dampingFactor;
        decreaseVel = true;
        moveSpeed = 0.f;
        golfBall.setPosition(golfBall.getPosition().x, golfBall.getPosition().y - golfBall.getRadius() <= 0.f ? golfBall.getRadius() :
			window.getSize().y - golfBall.getRadius());
    }

	else if (golfBall.getPosition().x - golfBall.getRadius() <= 0.f || golfBall.getPosition().x + golfBall.getRadius() >= window.getSize().x) {
		vel.x = -vel.x * dampingFactor;
		decreaseVel = true;
		moveSpeed = 0.f;
		golfBall.setPosition(golfBall.getPosition().x - golfBall.getRadius() <= 0.f ? golfBall.getRadius() : 
			window.getSize().x - golfBall.getRadius(), golfBall.getPosition().y);
	}
}

void Ball::checkCollisionWithGolfBallToWall(Walls& walls) {
	float dx = golfBall.getPosition().x - walls.GetPosition().x;
	float dy = golfBall.getPosition().y - walls.GetPosition().y;

	float ix = abs(dx) - ((walls.GetSize().x / 2.f) + golfBall.getRadius());
	float iy = abs(dy) - ((walls.GetSize().y / 2.f) + golfBall.getRadius());

	if (ix < 0.f && iy < 0.f) {
		float push = std::clamp(push, 0.f, 1.f);
		push = 0.f;

		if (ix > iy) {
			if (dx > 0.f) {
				golfBall.move(-ix * (1.f - push), 0.f);
				walls.Move(ix * push, 0.f);
			}

			else {
				golfBall.move(ix * (1.f - push), 0.f);
				walls.Move(-ix * push, 0.f);
			}

			vel.x = -vel.x * dampingFactor;
		}

		else {
			if (dy > 0.f) {
				golfBall.move(0.f, -iy * (1.f - push));
				walls.Move(0.f, iy * push);
			}

			else {
				golfBall.move(0.f, iy * (1.f - push));
				walls.Move(0.f, -iy * push);
			}

			vel.y = -vel.y * dampingFactor;
		}

		decreaseVel = true;
		moveSpeed = 0.f;
	}
}

void Ball::decreaseVelocity() {
	const float EPSILON = 0.01f;

	if (abs(vel.x) > 0.f || abs(vel.y) > 0.f) {
		vel.x *= velFriction;
		vel.y *= velFriction;

		if (std::hypot(vel.x, vel.y) < EPSILON) {
			vel.x = 0.f;
			vel.y = 0.f;
			move = false;
			decreaseVel = false;
		}
	}
}

bool Ball::isMouseClicked(sf::Vector2i pos) {
	if (sf::Mouse::isButtonPressed(sf::Mouse::Left) && isMouseOver(pos))
		return true;
	return false;
}

void Ball::Draw(sf::RenderWindow& window) {
	sf::VertexArray line(sf::Lines, 2);

	line[0].position = sf::Vector2f(0.f, 0.f);
	line[1].position = sf::Vector2f(25.f, 0.f);

	lineTransform.setPosition(golfBall.getPosition());

	window.draw(line, lineTransform.getTransform());
	window.draw(golfBall);
}