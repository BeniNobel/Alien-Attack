/***************************************
* Beni Nobel inganji
* Final Project
* File name: Squad.h
* Description: This file contains the declaration of the Squad class
*****************************************/

// Include directives
#pragma once // Include guard to ensure this header file is only included once
#include "gameHeader.h" // Include the game header file which contains necessary declarations and definitions

class Squad {
public:
	Squad(); // Default constructor

	~Squad(); // Destructor

	void drawSquad(RenderWindow& window); // Function to draw the squad of aliens

	void moveSquad(float deltaTime); // Function to move the squad of aliens

	void setSquad(); // Function to set the squad of aliens

	bool checkSquadCollision(Pixie& missile, RenderWindow& window); // Function to check for collision between the squad and the missile

	bool checkShipCollision(Pixie& ship, RenderWindow& window); // Function to check if the ship has been hit

	void terminateSquadMember(int index, RenderWindow& window); // Function to terminate a squad member

	void addSquadMember(string filename, float xPosition, float yPosition, int pixieType); // Function to add a squad member

	void checkSquadPosition(Pixie& ship, RenderWindow& window); // Function to check the position of the squad

	bool isSquadEmpty(); // Function to check if the squad is empty

	int squadShooter(); // Function to determine which squad member should shoot

	void initializeSquad(Squad& squad); // Function to initialize the squad

	void fire(Pixie& ship, RenderWindow& window, float deltaTime); // Function to fire missiles from the squad

	bool checkMissileOutOfBounds(); // Function to check if the missile is out of bounds

	void endGame(RenderWindow& window); // Function to end the game

private:
	list<unique_ptr<Alien>> squad; // Squad members owned by this squad
	int squadCount; // Variable to store the number of squad members
	int shipLives; // Variable to store the number of ship lives
	unique_ptr<Pixie> alienMissile; // Active missile owned by this squad
	bool isAlienRight[ALIEN_COUNT]; // Boolean array to track the direction of each squad member
	bool isAlienMissileOutofBounds; // Flag to indicate if the alien missile is out of bounds
	bool isShipHit; // Flag to indicate if the ship has been hit
	bool isOnScreen; // Flag to indicate if the missile is on the screen
	Clock firingClock; // Measures the cooldown between alien missiles
};
