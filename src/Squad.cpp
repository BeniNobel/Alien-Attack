/***************************************
* Beni Nobel inganji
* Final Project
* File name: Squad.cpp
* Description: This file contains the function definitions for the Squad class
*****************************************/

// Include the game header file which contains necessary declarations and definitions
#include "gameHeader.h"

/**
  Constructor for the Squad class
*/
Squad::Squad() {
	squadCount = ALIEN_COUNT; // Set the number of aliens in the squad
	alienMissile = nullptr; // Initialize the alien missile pointer
	std::fill_n(isAlienRight, ALIEN_COUNT, false); // Initialize the direction of all aliens to false (moving right)
	isAlienMissileOutofBounds = true; // Initialize the alien missile out of bounds flag
	isShipHit = false; // Initialize the ship hit flag
	isOnScreen = false;
	shipLives = 3; // Initialize the number of ship lives
}

/**
   Destructor for the Squad class
*/
Squad::~Squad() = default;

/**
  Function to set the squad of aliens
*/
void Squad::setSquad() {
	// Initialize the starting position of the squad
	int drawCount = 0;
	// Set the starting x-position of the squad
	float START_X = ALIEN_INITIAL_POS_X;
	// Set the starting y-position of the squad
	float START_Y = ALIEN_INITIAL_POS_Y;
	// Set the distance between squad members
	float squadDistance = SQUAD_SEPARATION;

	// Loop through the squad and set the position of each alien
	for (const auto& alien : squad) {
		// Check if we have reached the end of the squad
		if (drawCount < squadCount) {
			// Set the position of the alien
			alien->getMyPixie()->setPosition(START_X, START_Y);
			// Increment the x-position for the next alien
			START_X += squadDistance;
		}

		// Increment the counter for the next alien
		drawCount++;
	}
}

/**
  Function to draw the squad of aliens
  @param window The RenderWindow object to draw the squad
*/
void Squad::drawSquad(RenderWindow& window) {

	// Loop through the squad and draw each alien
	for (const auto& alien : squad) {
	
		// Draw the alien
		alien->getMyPixie()->draw(window);

	}
}

/**
  Function to move the squad of aliens
*/
void Squad::moveSquad(float deltaTime) {
	// Loop through the squad and move each alien
	int i = 0;
	const float movement = ALIEN_SPEED * deltaTime;
	for (const auto& alien : squad) {
		// Check if we have reached the end of the isAlienRight array
		if (i >= ALIEN_COUNT) {
			break; // Ensure we don't go beyond the bounds of isAlienRight
		}

		// If the alien is not moving left
		if (!isAlienRight[i]) {
			// Move the alien to the right
			alien->getMyPixie()->move(movement, 0);
		}
		// If the alien is moving right
		else {
			// Move the alien to the left
			alien->getMyPixie()->move(-movement, 0);
		}

		// Check for collision with the screen edges
		if (!isAlienRight[i] && alien->getMyPixie()->getX() > WINDOW_WIDTH - 10) {
			// If alien touches the right edge of the screen, reverse the direction
			isAlienRight[i] = true; // Set the flag indicating that the alien is moving left
			alien->getMyPixie()->setPosition(WINDOW_WIDTH - 30, alien->getMyPixie()->getY() + 35); // Move the alien down
		}
		else if (isAlienRight[i] && alien->getMyPixie()->getX() <= 0) {
			// If alien touches the left edge of the screen, reverse the direction
			isAlienRight[i] = false; // Set the flag indicating that the alien is moving right
			alien->getMyPixie()->setPosition(0, alien->getMyPixie()->getY() + 35); // Move the alien down
		}
		// Increment the counter for the next alien
		i++;
	}
}

/**
  Function to check for collision between the squad and the missile
  @param missile The Pixie object representing the missile
  @return True if there is a collision, false otherwise
*/
bool Squad::checkSquadCollision(Pixie& missile, RenderWindow& window) {
	// Loop through the squad and check for collision with the missile
	for (auto& alien : squad) {
		// Check for collision between the missile and the alien
		if (missile.getSprite().getGlobalBounds().intersects(alien->getMyPixie()->getSprite().getGlobalBounds())) {
			// If there is a collision, erase the alien from the squad
			terminateSquadMember(alien->getMyPixie()->getID(), window);
			// Return true to indicate that there is a collision
			return true;
		}
	}
	// Return false to indicate that there is no collision
	return false;
}

/**
  Function to check if the ship has been hit by an alien missile
  @param ship The Pixie object representing the ship
  @param window The RenderWindow object to display the game
  @return True if the ship was hit, false otherwise
*/
bool Squad::checkShipCollision(Pixie& ship, RenderWindow& window) {
	// Check if the alien missile exists
	if (alienMissile != nullptr) {
		// Check for collision between the ship and the alien missile
		if (alienMissile->getSprite().getGlobalBounds().intersects(ship.getSprite().getGlobalBounds())) {

			// Set the flag indicating that the ship was hit by an alien missile
			isShipHit = true;

			// Handle collision between the ship and the alien missile
			ship.setPosition(OFFSCREEN_POSITION_X, OFFSCREEN_POSITION_Y); // Reset the ship's position
			cout << "Ship Hit!" << endl;

			// Decrement the number of ship lives
			shipLives--;

			// Display the number of ship lives
			cout << "Ship Lives: " << shipLives << endl;

			// Pause the game for a few seconds
			sleep(seconds(0.5));

			// If Ship has no more lives, end the game
			if (shipLives <= 0) {
				// End the game
				endGame(window);
			}
			// If the ship still has lives, reset the ship's position
			else {
				// Reset the ship's position
				ship.setPosition(SHIP_INITIAL_POS_X, SHIP_INITIAL_POS_Y);
			}

			// The missile is no longer on the screen, set the flag to false
			isOnScreen = false;

			// Destroy the missile after it hits the ship.
			alienMissile.reset();
			isAlienMissileOutofBounds = true;

			// Return true to indicate that the ship was hit
			return true;
		}
	}
	// Return false to indicate that the ship was not hit
	return false;
}

/**
  Function to terminate a squad member
  @param index The index of the squad member to terminate
*/
void Squad::terminateSquadMember(int index, RenderWindow& window) {
	// Loop through the squad and terminate the squad member with the corresponding index
	for (auto it = squad.begin(); it != squad.end(); it++) {
		// Check if the squad member's ID matches the index
		if ((*it)->getMyPixie()->getID() == index) {
			// Erase the squad member from the squad
			squad.erase(it);
			// Decrement the number of squad members
			squadCount--;
			// Exit the loop after terminating the squad member
			break;
		}
	}
}

/**
  Function to add a squad member
  @param filename The filename of the image to load
  @param xPosition The x-coordinate of the squad member
  @param yPosition The y-coordinate of the squad member
  @param pixieType The type of Pixie object to create
*/
void Squad::addSquadMember(string filename, float xPosition, float yPosition, int pixieType) {
	// Create a new alien object and transfer ownership to the squad.
	squad.push_back(make_unique<Alien>(filename, xPosition, yPosition, pixieType));
}

/**
   Function to check the position of the squad
   @param ship The Pixie object representing the ship
   @param window The RenderWindow object to display the game
*/
void Squad::checkSquadPosition(Pixie& ship, RenderWindow& window) {
	// Loop through the squad and check the position of each alien
	for (const auto& alien : squad) {
		// Check if the alien has reached the ship
		if (alien->getMyPixie()->getY() >= ship.getY()) {
			// Display the game over message
			cout << "Game Over!" << endl;
			// End the game
			endGame(window);
		}
	}
}

/**
   Function to check if the squad is empty
   @return True if the squad is empty, false otherwise
*/
bool Squad::isSquadEmpty() {
	// Return true if the squad is empty, false otherwise
	return squad.empty();
}

/**
  Function to initialize the squad
  @param squad The squad object to initialize
*/
void Squad::initializeSquad(Squad& squad) {
	// Add squad members to the squad
	for (int i = 0; i < squadCount; i++) {
		// Add a squad member to the squad
		squad.addSquadMember("assets/images/alien.bmp", ALIEN_INITIAL_POS_X, ALIEN_INITIAL_POS_Y, UNDEFINED_PIXIE);
	}
}

/**
  Function to determine which squad member should shoot
  @return The index of the squad member that should shoot
*/
int Squad::squadShooter() {
	// Check if the squad is empty
	if (squad.empty()) {
		// Return -1 if the squad is empty
		return -1;
	}
	
	// Generate a random index for the shooter
	int shooterIndex = 5 + rand() % 10;
	
	// Return the shooter index
	return shooterIndex;
}

/**
  Function to fire missiles from the squad
  @param ship The Pixie object representing the ship
  @param window The RenderWindow object to display the game
*/
void Squad::fire(Pixie& ship, RenderWindow& window, float deltaTime) {
	// Check if the squad is not empty and no missile is out of bounds or ship hit
	if (!squad.empty() && isAlienMissileOutofBounds && !isShipHit && !isOnScreen
		&& firingClock.getElapsedTime().asSeconds() >= FIRING_INTERVAL) {
		// Determine which squad member should shoot
		int shooterID = squadShooter();

		// Iterate through the squad member with the corresponding ID
		for (auto& alien : squad) {
			// Check if the alien's ID matches the shooter ID
			if (alien->getMyPixie()->getID() == shooterID) {
				// Calculate the position of the missile in front of the chosen alien
				float missileX = alien->getMyPixie()->getX();
				float missileY = alien->getMyPixie()->getY();

				// Create a new alien missile object
				alienMissile = make_unique<Pixie>("assets/images/missile.bmp", missileX, missileY, UNDEFINED_PIXIE);

				// Set the flag indicating that the missile is on the screen
				isOnScreen = true;
				firingClock.restart();

				// Exit the loop after finding the squad member that should shoot
				break;
			}
		}
	}

	// Check if the alien missile is not null
	if(alienMissile != nullptr){
		// Draw the alien missile
		alienMissile->draw(window);
		// Move the alien missile
		alienMissile->move(0, MISSILE_SPEED * deltaTime);
	}
	
	// Check if the alien missile is out of bounds
	isAlienMissileOutofBounds = checkMissileOutOfBounds();

	// If the missile is out of bounds, reset the boolean flags
	if (isAlienMissileOutofBounds) {
		// Reset the flag indicating that the missile is on the screen
		isOnScreen = false;
		// Reset the flag indicating that the ship was not hit
		isShipHit = false;
	}
}

/**
  Function to check if the missile is out of bounds
  @return True if the missile is out of bounds, false otherwise
*/
bool Squad::checkMissileOutOfBounds() {
	// Check if the alien missile is null
	if (alienMissile == nullptr) {
		// No active missile is equivalent to a missile being out of bounds.
		return true;
	}

	// Check if the missile has gone out of bounds
	if (alienMissile->getY() > WINDOW_HEIGHT) {
		// Destroy the missile when it leaves the screen.
		alienMissile.reset();
		// Set the flag indicating that the missile is out of bounds
		isAlienMissileOutofBounds = true;
		
		// Return true to indicate that the missile is out of bounds
		return true;
	}

	// Return false if the missile is not out of bounds
	return false;
}


/**
  Function to end the game
  @param window The RenderWindow object to display the game
*/
void Squad::endGame(RenderWindow& window) {
	// Declare a font object
	Font font;
	// Load the font
	font.loadFromFile("assets/fonts/arial.ttf");
	// Create a text object to display the game over message
	Text text("Game Over", font, 50);
	// Set the position of the text
	text.setPosition(WINDOW_WIDTH / 2.0f - 100, WINDOW_HEIGHT / 2.0f - 50);
	// Set the color of the text
	text.setFillColor(Color::White);
	// Draw the text on the window
	window.draw(text);
	// Display the game over message
	window.display();

	// Pause the game for a few seconds
	sleep(seconds(3));

	// Close the game window
	window.close();
}
