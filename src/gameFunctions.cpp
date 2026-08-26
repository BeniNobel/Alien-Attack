/***************************************
* Beni Nobel inganji
* Final Project
* File name: gameFunctions.cpp
* Description: This file contains game functions
*****************************************/

// Include the game header file which contains necessary declarations and definitions
#include "gameHeader.h"

/**
 * Handles the movement of the ship based on keyboard input.
 * Moves the ship left or right by a certain distance when the corresponding arrow keys are pressed.
 * @param ship The Pixie object representing the ship.
 * @param deltaTime Seconds elapsed since the previous frame.
 */
void moveShip(Pixie& ship, float deltaTime) {
	const float movement = SHIP_SPEED * deltaTime;

	if (Keyboard::isKeyPressed(Keyboard::Left) && ship.getX() > 0)
	{
		// Move the ship left by a certain distance if the left arrow key is pressed and the ship is not at the left edge of the screen
		ship.move(-movement, 0);
	}
	else if (Keyboard::isKeyPressed(Keyboard::Right) && ship.getX() <= WINDOW_WIDTH - 40)
	{
		// Move the ship right by a certain distance if the right arrow key is pressed and the ship is not at the right edge of the screen
		ship.move(movement, 0);
	}
	else if (Keyboard::isKeyPressed(Keyboard::Up) && ship.getY() > WINDOW_HEIGHT * 0.7)
	{
		// Move the ship up by a certain distance if the up arrow key is pressed and the ship is not at the top edge of the screen
		ship.move(0, -movement);
	}
	else if (Keyboard::isKeyPressed(Keyboard::Down) && ship.getY() <= WINDOW_HEIGHT - 40)
	{
		// Move the ship down by a certain distance if the down arrow key is pressed and the ship is not at the bottom edge of the screen
		ship.move(0, movement);
	}
}

