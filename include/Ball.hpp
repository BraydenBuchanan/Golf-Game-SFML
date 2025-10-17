#pragma once
#include <SFML/Graphics.hpp>
#include <memory>

#include "Assets.hpp"
#include  "Walls.hpp"

#define WIDTH 500.f
#define HEIGHT 500.f
#define PI 3.14159265359f

class Ball {
public:
	Ball();

	void changeBallColor(sf::Color color) { golfBall.setFillColor(color); }
	void SetRadius(float radius) { golfBall.setRadius(radius); }
	void SetPosition(sf::Vector2f pos) { golfBall.setPosition(pos); }
	int setStage(int stageCode);

	void updateGolfBall(float dt, bool relase);
	void updateLineTransform(sf::Vector2f pos);
	void Move(float dt);

	void checkCollisionWithWindow(sf::RenderWindow& window);
	void checkCollisionWithGolfBallToWall(Walls& walls);

	void decreaseVelocity();
	void setVelocity(sf::Vector2f velocity) { vel.x = std::clamp(velocity.x, -60.f, 60.f); vel.y = std::clamp(velocity.y, -60.f, 60.f); }
	bool isVelocityFullyDecreasd() { return (abs(vel.x) < 1.0f && abs(vel.y) < 1.0f) ? true : (abs(vel.x) == 0 && abs(vel.y) == 0) ? true : false; }


	bool isMouseClicked(sf::Vector2i pos);
	bool isMouseOver(sf::Vector2i pos) { return golfBall.getGlobalBounds().contains(sf::Vector2f(pos)); }

	void stopMovement() { moveSpeed = 0.f; vel = { 0.f, 0.f }; canMove = false; }
	void reset() { golfBall.setPosition(pos); canMove = true; }

	sf::Vector2f GetPosition() { return golfBall.getPosition(); canMove = true; }
	float GetRadius() { return golfBall.getRadius(); }
	sf::Vector2f GetVelocity() { return vel; }

	void Draw(sf::RenderWindow& window);
private:
	sf::CircleShape golfBall;

	sf::Vector2f pos;
	sf::Vector2f vel;

	bool decreaseVel;

	float moveSpeed = 0.5f;

	float dampingFactor = 0.55f;

	float friction = 0.1f;
	float velFriction = 0.95f;

	sf::Transformable lineTransform;
	float rotationAngle;

	bool move;
	bool canMove;
private:
	Assets assets;
};