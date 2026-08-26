/***************************************
* Beni Nobel inganji
* Final Project
* File name: Alien.h
* Description: This file contains the declaration of the Alien class
*****************************************/

// Include directives
#pragma once // Include guard to ensure this header file is only included once
#include "gameHeader.h" // Include the game header file which contains necessary declarations and definitions

class Alien {
public:
	Alien(); // Default constructor

	~Alien(); // Destructor
	
	Alien(string filename, float xPosition, float yPosition, int pixieType); // Constructor with parameters

	void move(float deltaTime); // Function to move the alien

	void draw(RenderWindow& window); // Function to draw the alien

	Pixie* getMyPixie() {
		return myPixie.get();
	}

private:
	bool isAlienRight; // Boolean flag to track the direction of the alien
	unique_ptr<Pixie> myPixie; // Pixie owned by this alien
};
