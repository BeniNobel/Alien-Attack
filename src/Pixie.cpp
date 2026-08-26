/***************************************
* Beni Nobel inganji
* Final Project
* File name: Pixie.cpp
* Description: This file contains the function definitions for the Pixie class
*****************************************/

// Include the game header file which contains necessary declarations and definitions
#include "gameHeader.h"

// Initialize the static variable for the next Pixie ID
int Pixie::nextPixieID = 0;

// Default constructor for the Pixie class
Pixie::Pixie() {
	pixieX = 0; // Initialize the x coordinate of the Pixie
	pixieY = 0; // Initialize the y coordinate of the Pixie
	myID = nextPixieID++; // Assign a unique ID to the Pixie instance
	pixieType = UNDEFINED_PIXIE; // Set the type of the Pixie to undefined
}

// Constructor with parameters for the Pixie class
Pixie::Pixie(string textureFile, float startingX, float startingY, int type) {
	pixieX = startingX; // Set the initial x coordinate of the Pixie
	pixieY = startingY; // Set the initial y coordinate of the Pixie
	myID = nextPixieID++; // Assign a unique ID to the Pixie instance
	pixieType = type; // Set the type of the Pixie
	pixieTexture.loadFromFile(textureFile); // Load texture from file
	pixie.setTexture(pixieTexture); // Set the texture for the Pixie sprite
	pixie.setPosition(startingX, startingY); // Set the initial position of the Pixie
}

// Destructor for the Pixie class
Pixie::~Pixie() {
	// No dynamic memory to release
}

// Draw the Pixie on the given render window
void Pixie::draw(RenderWindow& window) {
	window.draw(pixie); // Draw the Pixie sprite on the render window
}

// Move the Pixie by the given offset in x and y directions
void Pixie::move(float offsetX, float offsetY) {
	pixie.move(offsetX, offsetY); // Move the Pixie sprite by the given offset
}

// Set the scale of the Pixie sprite
void Pixie::setScale(float xScale, float yScale) {
	pixie.setScale(xScale, yScale); // Set the scale of the Pixie sprite
}

// Set the position of the Pixie sprite
void Pixie::setPosition(float x, float y) {
	pixieX = x; // Update the x coordinate of the Pixie
	pixieY = y; // Update the y coordinate of the Pixie
	pixie.setPosition(pixieX, pixieY); // Set the position of the Pixie sprite
}

// Set the type of the Pixie to the value passed in
void Pixie::setType(int type) {
	pixieType = type; // Set the type of the Pixie
}

// Set the x value of the Pixie and also set the x value in the Sprite
void Pixie::setX(float x) {
    pixieX = x; // Update the x coordinate of the Pixie
    pixie.setPosition(pixieX, pixie.getPosition().y); // Set the x coordinate in the Sprite
}

// Set the y value of the Pixie and also set the y value in the Sprite
void Pixie::setY(float y) {
	pixieY = y; // Update the y coordinate of the Pixie
	pixie.setPosition(pixie.getPosition().x, pixieY); // Set the y coordinate in the Sprite
}

// Set the texture source file for the Pixie sprite
void Pixie::setTextureSourceFile(string textureFile) { // Check if texture loading fails
	if (!pixieTexture.loadFromFile(textureFile)) {
		// Display error message if texture loading fails
		cout << "Unable to load texture file: " << textureFile << endl;
	}
	else {
		pixie.setTexture(pixieTexture); // Set the texture for the Pixie sprite
	}
}