/***************************************
* Beni Nobel inganji
* Final Project
* File name: Alien.cpp
* Description: This file contains the function definitions for the Alien class
*****************************************/

// Include the game header file which contains necessary declarations and definitions
#include "gameHeader.h"

/**
  Default constructor for the Alien class
*/
Alien::Alien() {
	isAlienRight = false;
	myPixie = make_unique<Pixie>();
}

/**
  Constructor with parameters for the Alien class
  @param filename The filename of the image for the alien
  @param xPosition The initial x position of the alien
  @param yPosition The initial y position of the alien
  @param pixieType The type of the alien
*/
Alien::Alien(string filename, float xPosition, float yPosition, int pixieType) {
	isAlienRight = false;
	myPixie = make_unique<Pixie>(filename, xPosition, yPosition, pixieType);
}

/**
  Destructor for the Alien class 
*/
Alien::~Alien() = default;

/**
   Function to move the alien horizontally and vertically 
*/
void Alien::move(float deltaTime) {
	isAlienRight = false;
	const float movement = ALIEN_SPEED * deltaTime;

	// Move the alien horizontally based on its current direction
	if (isAlienRight) {
		myPixie->move(movement, 0);
	}
	else {
		myPixie->move(-movement, 0);
	}

	// Check for collision with the screen edges
	if (myPixie->getX() > WINDOW_WIDTH - 30) {
		// If alien touches the right edge of the screen, reverse the direction
		isAlienRight = false; // Set the flag indicating that the alien is moving left
		myPixie->setPosition(WINDOW_WIDTH - 30, myPixie->getY() + 15); // Move the alien down
	}
	else if (myPixie->getX() <= 0) {
		// If alien touches the left edge of the screen, reverse the direction
		isAlienRight = true; // Set the flag indicating that the alien is moving right
		myPixie->setPosition(0, myPixie->getY() + 15); // Move the alien down
	}
}

/**
  Function to draw the alien on the given render window
  @param window The render window to draw the alien on
*/
void Alien::draw(RenderWindow& window) {
	// Draw the alien
	window.draw(myPixie->getSprite());
}
