/***************************************
* Beni Nobel inganji
* Final Project
* File name: MainMenu.h
* Description: This file contains the declaration of the mainMenu class
*****************************************/

// Include directives
#pragma once // Include guard to ensure this header file is only included once
#include "gameHeader.h" // Include the game header file which contains necessary declarations and definitions

#define MAX_MAIN_MENU 3 // Maximum number of main menu options

class MainMenu {
public:
	MainMenu(float width, float height); // Constructor

	~MainMenu() = default; // Destructor

	void drawMenu(RenderWindow& window); // Function to draw the main menu

	void moveUp(); // Function to move the selection up

	void moveDown(); // Function to move the selection down

	int mainMenuPressed() const {
		return MainMenuSelected;
	}

private:
	int MainMenuSelected; // Variable to store the selected menu option
	Font font; // Font object for the menu text
	Text menu[MAX_MAIN_MENU]; // Array to store the menu options
};
