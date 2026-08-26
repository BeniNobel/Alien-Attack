/***************************************
* Beni Nobel inganji
* Final Project
* File name: Pixie.h
* Description: This file contains the declaration of the Pixie class
*****************************************/

// Include directives
#pragma once // Include guard to ensure this header file is only included once
#include "gameHeader.h" // Include the game header file which contains necessary declarations and definitions

class Pixie {
public:
	Pixie(); // default constructor
	Pixie(string textureFile, float startingX, float startingY, int type); // constructor with parameters
	~Pixie(); // destructor
	void draw(RenderWindow& window); // draw the pixie on the screen
	void move(float offsetX, float offsetY); // move the pixie by the given amount
	void setScale(float xScale, float yScale); // set the scale of the pixie
	void setPosition(float x, float y); // set the position of the pixie

	// get functions

	// returns the current x location
	float getX() {
		return pixie.getPosition().x;
	}

	// returns the current y location
	float getY() {
		return pixie.getPosition().y;
	}
	// returns the sprite object
	Sprite getSprite() {
		return pixie;
	}
	// returns the texture object
	Texture getTexture() {
		return pixieTexture;
	}
	// returns the integer vsalue of the ID
	int getID() {
		return myID;
	}
	// returns the type value
	int getType() {
		return pixieType;
	}

	// returns the pointer to the object itself
	Pixie* getSelfPointer() {
		return this;
	}

	// set functions
	void setType(int type); // sets the type to the value passed in
	void setX(float x); // sets the x value and also sets the x value in the Sprite
	void setY(float y); // sets the y value and also sets the y value in the Sprite
	void setTextureSourceFile(string textureFile); // Passed the name of an image file

private:
	Texture pixieTexture; // the texture for the pixie
	Sprite pixie; // the pixie is a sprite
	float pixieX; // the x location of the pixie
	float pixieY; // the y location of the pixie
	static int nextPixieID; // the next ID to be assigned to a pixie
	int myID; // a unique ID for the pixie
	int pixieType; // the type of pixie
};