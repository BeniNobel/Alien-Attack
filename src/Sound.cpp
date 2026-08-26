/***************************************
* Beni Nobel inganji
* Final Project
* File name: Sound.cpp
* Description: This file contains the implementation of the SoundManager class
*****************************************/

// Include the game header file which contains necessary declarations and definitions
#include "gameHeader.h"

/**
  Constructor for the SoundManager class
*/
SoundManager::SoundManager() {
    // Load the shoot sound buffer and set up the sound
    if (!shootBuffer.loadFromFile("assets/sounds/shoot.mp3")) {
        // Handle error loading shoot sound file
        cout << "Error loading shoot sound file" << endl;
    }
    // Set the buffer for the shoot sound
    shootSound.setBuffer(shootBuffer);

    // Load the hit sound buffer and set up the sound
    if (!hitBuffer.loadFromFile("assets/sounds/hit.wav")) {
        // Handle error loading hit sound file
        cout << "Error loading hit sound file" << endl;
    }
    // Set the buffer for the hit sound
    hitSound.setBuffer(hitBuffer);
}

/**
  Function to play the shoot sound
*/
void SoundManager::playShootSound() {
    shootSound.play();
}

/**
   Function to play the hit sound
*/
void SoundManager::playHitSound() {
    hitSound.play();
}

/**
   Function to play the background music
   @param filename The filename of the background music file
   @param volume The volume of the background music
*/
void SoundManager::playBackgroundMusic(string filename, float volume) {
    // Load background music and set up music
    if (!backgroundMusic.openFromFile(filename)) {
		// Handle error loading background music file
		cout << "Error loading background music file" << endl;
	}

    // Set the volume
	backgroundMusic.setVolume(volume);

    // Set the loop
	backgroundMusic.setLoop(true);
    
	// Play the background music
	backgroundMusic.play();
}