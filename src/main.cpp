#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>

#include "Ball.hpp"
#include "Hole.hpp"
#include "Walls.hpp"
#include "Ground.hpp"
#include "Assets.hpp"



int main() {
	sf::RenderWindow window(sf::VideoMode(500, 500), "Golf");
	sf::Event event;

	window.setFramerateLimit(60.f);

	Ball ball;
	Hole hole(ball);
	Ground ground;
	Assets assets;

	std::vector<Walls>walls;

	float dt;
	sf::Clock clock;

	bool release = false;
	bool setSpeed = false;
	bool canRelease = false;

	bool isDragging = false;
	sf::Vector2i mousePosVector;

	sf::Vector2f lineVector;

	int currentStage = 0;


	int par = 0;
	bool parIncrement = false;

	sf::Text parTxt;
	parTxt.setCharacterSize(15.f);
	parTxt.setFillColor(sf::Color::White);
	parTxt.setString("Par: " + std::to_string(par));

	std::unique_ptr<sf::Font> parFont = std::make_unique<sf::Font>();
	parFont->loadFromFile(assets.FONT);
	parTxt.setFont(*parFont);
	
	//parTxt.setPosition(30, 30);

	while (window.isOpen()) {
		dt = clock.restart().asSeconds();

		sf::Vector2i mousePos = sf::Mouse::getPosition(window);
		sf::Vector2i initialMousePos;

		while (window.pollEvent(event)) {
			if (event.type == sf::Event::Closed)
				window.close();

			else if (event.type == sf::Event::MouseButtonPressed && ball.isVelocityFullyDecreasd()) {
				if (event.mouseButton.button == sf::Mouse::Left) {
					release = false;
					isDragging = true;
					setSpeed = true;
					parIncrement = false;

					initialMousePos = sf::Mouse::getPosition(window);

					mousePosVector.x = initialMousePos.x - mousePos.x;
					mousePosVector.y = initialMousePos.y - mousePos.y;
				}
			}

			else if (event.type == sf::Event::MouseMoved && isDragging && canRelease) {
				sf::Vector2i currentMousePos = sf::Mouse::getPosition(window);
				ball.updateLineTransform(sf::Vector2f(currentMousePos - mousePosVector));
			}

			else if (event.type == sf::Event::MouseButtonReleased && canRelease && ball.isVelocityFullyDecreasd()) {
				isDragging = false;
				release = true;
				setSpeed = false;
				canRelease = false;

				if (!parIncrement) {
					par++;
					parIncrement = true;
				}

				// INITIAL VELOCITY
				sf::Vector2f ballPos = ball.GetPosition();
				sf::Vector2f mouseReleasePos = sf::Vector2f(sf::Mouse::getPosition(window));
				sf::Vector2f velocity = ballPos - mouseReleasePos; 

				float speedFactor = 0.5f;
				velocity *= speedFactor;

				ball.setVelocity(velocity);
				/***********************************************************/
			}
		}

		parTxt.setString("Par: " + std::to_string(par));

		if (ball.isMouseClicked(mousePos))
			canRelease = true;

		int newStage = ball.setStage(hole.stage);

		if (newStage != currentStage) {
			currentStage = newStage;
			walls.clear();

			if (currentStage == 1) {
				par = 0;
				walls.push_back(Walls({ 100.f, 50.f }, { 250.f, 200.f }, sf::Color(2.f, 170.f, 2.f)));
			}

			else if (currentStage == 2) {
				par = 0;
				walls.push_back(Walls({ 50.f, 250.f }, { 100.f, 200.f }, sf::Color(2.f, 170.f, 2.f)));
				walls.push_back(Walls({ 50.f, 250.f }, { 400.f, 200.f }, sf::Color(2.f, 170.f, 2.f)));
				walls.push_back(Walls({ 150.f, 50.f }, { 250.f, 200.f }, sf::Color(2.f, 170.f, 2.f)));
			}

			else if (currentStage == 3) {
				par = 0;
				walls.push_back(Walls({ 50.f, 250.f }, { 100.f, 300.f }, sf::Color(2.f, 170.f, 2.f)));
				walls.push_back(Walls({ 20.f, 250.f }, { 320.f, 100.f }, sf::Color(2.f, 170.f, 2.f)));
				walls.push_back(Walls({ 150.f, 50.f }, { 250.f, 200.f }, sf::Color(2.f, 170.f, 2.f)));
			}
		}
		
		ball.updateGolfBall(dt, release);
		ball.Move(dt);

		ball.checkCollisionWithWindow(window);
		hole.whenInHole(ball);

		for (auto& wall : walls)
			ball.checkCollisionWithGolfBallToWall(wall);

		ball.decreaseVelocity();

		window.clear();

		ground.Draw(window);
		hole.Draw(window);
		ball.Draw(window);

		for (auto& wall : walls)
			wall.Draw(window);
		
		window.draw(parTxt);
		window.display();
	}
}
