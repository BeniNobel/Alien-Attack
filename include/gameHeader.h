/***************************************
* Beni Nobel inganji
* Final Project
* File name: gameHeader.h
* Description: This file contains the function prototypes and includes necessary libraries.
*****************************************/

// Include directives
#pragma once
#include <iostream>
#include <algorithm>
#include <time.h>
#include <string>
#include <list>
#include <memory>
using namespace std;

// SFML graphics library
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
using namespace sf;

// Constants for the game

// Window dimensions
const int WINDOW_WIDTH = 800; // Window width
const int WINDOW_HEIGHT = 600; // Window height

// Title of the game window
const string GAME_TITLE = "Alien Attack";

// Missile constants
const float MISSILE_INITIAL_POS_X = -100.0f; // Initial position of the missile on the x-axis
const float MISSILE_INITIAL_POS_Y = -100.0f; // Initial position of the missile on the y-axis
const float MISSILE_SPEED = 600.0f; // Missile movement speed in pixels per second

// Ship constants
const float SHIP_SPEED = 300.0f; // Ship movement speed in pixels per second
const int SHIP_LIVES = 3; // Number of ship lives
const float SHIP_INITIAL_POS_X = WINDOW_WIDTH / 2.0f; // Initial position of the ship on the x-axis
const float SHIP_INITIAL_POS_Y = WINDOW_HEIGHT * 0.7; // Initial position of the ship on the y-axis

// Alien constants
const float ALIEN_INITIAL_POS_X = 0.0f; // Initial position of the alien on the x-axis
const float ALIEN_INITIAL_POS_Y = 0.0f; // Initial position of the alien on the y-axis
const float ALIEN_SPEED = 300.0f; // Alien movement speed in pixels per second
const int ALIEN_COUNT = 10; // Number of aliens in the squad

// Squad constants
const float SQUAD_SEPARATION = 50.0f; // Separation between aliens

// Pixie constants
const int UNDEFINED_PIXIE = -1; // Undefined Pixie type
const int PLAYER_SHIP_PIXIE = 0; // Player ship Pixie type
const int PLAYER_MISSILE_PIXIE = 1; // Player missile Pixie type
const int BACKGROUND_PIXIE = 2; // Background Pixie type

// Fire constants
const float FIRING_INTERVAL = 3.0f; // Time interval between firing of missiles (in seconds)
const float MAX_FRAME_TIME = 0.1f; // Prevent large movement jumps after a pause

// Background constants
const float BACKGROUND_INITIAL_POS_X = 0.0f; // Initial position of the background on the x-axis
const float BACKGROUND_INITIAL_POS_Y = 0.0f; // Initial position of the background on the y-axis
const float BACKGROOUND_SCALE_X = 1.5f; // Background scale on the x-axis
const float BACKGROOUND_SCALE_Y = 1.5f; // Background scale on the y-axis

// Sound constants
const float BACKGROUND_VOLUME = 50.0f; // Background music volume

// Offscreen position for pixies
const float OFFSCREEN_POSITION_X = -100.0f; // Offscreen position of pixies on the x-axis
const float OFFSCREEN_POSITION_Y = -100.0f; // Offscreen position of pixies on the y-axis

// Include custom class headers
#include "Pixie.h"
#include "Sound.h"
#include "Alien.h"
#include "Squad.h"
#include "MainMenu.h"

// Game Functions
void moveShip(Pixie& ship, float deltaTime); // Function to move the ship
