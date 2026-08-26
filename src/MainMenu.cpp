/***************************************
* Beni Nobel inganji
* Final Project
* File name: MainMenu.cpp
* Description: This file contains the function definitions for the mainMenu class
*****************************************/

// Include the game header file which contains necessary declarations and definitions
#include "gameHeader.h"

/**
	This function is the constructor for the mainMenu class.
*/
MainMenu::MainMenu(float width, float height) {
	if (!font.loadFromFile("assets/fonts/AlexandriaFLF.ttf")) {
		// Handle error loading font file
		cout << "Error loading font file" << endl;
	}

	// Play button
	menu[0].setFont(font);
	menu[0].setFillColor(Color::White);
	menu[0].setString("Play");
	menu[0].setCharacterSize(70);
	menu[0].setPosition(width / 2.0f, height / 3.0f);

	// About button
	menu[1].setFont(font);
	menu[1].setFillColor(Color::White);
	menu[1].setString("About");
	menu[1].setCharacterSize(70);
	menu[1].setPosition(width / 2.0f, height / 3.0f + 100.0f);

	// Exit button
	menu[2].setFont(font);
	menu[2].setFillColor(Color::White);
	menu[2].setString("Exit");
	menu[2].setCharacterSize(70);
	menu[2].setPosition(width / 2.0f, height / 3.0f + 200.0f);

	for (auto& menuItem : menu) {
		const FloatRect bounds = menuItem.getLocalBounds();
		menuItem.setOrigin(bounds.left + bounds.width / 2.0f, 0.0f);
	}

	MainMenuSelected = 0;
	menu[MainMenuSelected].setFillColor(Color::Blue);
}

/**
  Function to draw the main menu
  @param window The RenderWindow object to draw the menu on
*/
void MainMenu::drawMenu(RenderWindow& window) {
	for (int i = 0; i < MAX_MAIN_MENU; i++) {
		window.draw(menu[i]);
	}
}

/**
  Function to move the selection up
*/
void MainMenu::moveUp() {
	menu[MainMenuSelected].setFillColor(Color::White);
	MainMenuSelected = (MainMenuSelected + MAX_MAIN_MENU - 1) % MAX_MAIN_MENU;
	menu[MainMenuSelected].setFillColor(Color::Blue);
}

/**
  Function to move the selection down
*/
void MainMenu::moveDown() {
	menu[MainMenuSelected].setFillColor(Color::White);
	MainMenuSelected = (MainMenuSelected + 1) % MAX_MAIN_MENU;
	menu[MainMenuSelected].setFillColor(Color::Blue);
}
