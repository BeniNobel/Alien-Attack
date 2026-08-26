/***************************************
* Beni Nobel inganji
* Final Project
* File name: game.cpp
* Description: This file contains the main function
*****************************************/

// Include the game header file which contains necessary declarations and definitions
#include "gameHeader.h"

/**
    This function is the entry point for the program.
*/
int main() {
    // Seed the random number generator
    srand(time(0));

    // Create the window for graphics.
    RenderWindow window(VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), GAME_TITLE);

    // Limit the framerate to 60 frames per second
    window.setFramerateLimit(60);

    MainMenu mainMenu(WINDOW_WIDTH, WINDOW_HEIGHT);
    Font aboutFont;
    if (!aboutFont.loadFromFile("assets/fonts/AlexandriaFLF.ttf")) {
        cout << "Error loading About screen font" << endl;
    }

    Text aboutTitle("Alien Attack", aboutFont, 60);
    aboutTitle.setPosition(240.0f, 130.0f);
    aboutTitle.setFillColor(Color::Blue);

    Text aboutText(
        "Defend Earth from the alien squad!\n\n"
        "Arrow Keys: Move\n"
        "Space: Fire\n\n"
        "Press Enter or Escape to return",
        aboutFont,
        28
    );
    aboutText.setPosition(210.0f, 240.0f);

    bool startGame = false;
    bool showingAbout = false;

    while (window.isOpen() && !startGame) {
        Event event;

        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) {
                window.close();
            }
            else if (event.type == Event::KeyPressed) {
                if (showingAbout) {
                    if (event.key.code == Keyboard::Enter || event.key.code == Keyboard::Escape) {
                        showingAbout = false;
                    }
                }
                else if (event.key.code == Keyboard::Up) {
                    mainMenu.moveUp();
                }
                else if (event.key.code == Keyboard::Down) {
                    mainMenu.moveDown();
                }
                else if (event.key.code == Keyboard::Escape) {
                    window.close();
                }
                else if (event.key.code == Keyboard::Enter) {
                    switch (mainMenu.mainMenuPressed()) {
                        case 0:
                            startGame = true;
                            break;
                        case 1:
                            showingAbout = true;
                            break;
                        case 2:
                            window.close();
                            break;
                    }
                }
            }
        }

        if (!window.isOpen() || startGame) {
            break;
        }

        window.clear();
        if (showingAbout) {
            window.draw(aboutTitle);
            window.draw(aboutText);
        }
        else {
            mainMenu.drawMenu(window);
        }
        window.display();
    }

    if (!window.isOpen()) {
        return 0;
    }

    // Load ship texture
    Pixie ship("assets/images/ship.png", SHIP_INITIAL_POS_X, SHIP_INITIAL_POS_Y, UNDEFINED_PIXIE);

    // Load background texture
    Pixie background("assets/images/stars.jpg", BACKGROUND_INITIAL_POS_X, BACKGROUND_INITIAL_POS_Y, UNDEFINED_PIXIE);

    // Scale the background
    background.setScale(BACKGROOUND_SCALE_X, BACKGROOUND_SCALE_Y);

    // Load missile texture
    Pixie missile("assets/images/missile.bmp", MISSILE_INITIAL_POS_X, MISSILE_INITIAL_POS_Y, UNDEFINED_PIXIE);

    // Create an alien object
    Alien alien;

    // Create the squad of aliens
    Squad squad;

    // Initialize the squad
    squad.initializeSquad(squad);

    // Set the squad
    squad.setSquad();

    // Boolean flag to track if a missile is in flight
    bool isMissileInFlight = false;

    // Initialize sound manager
    SoundManager soundManager;

    // Play background music
    soundManager.playBackgroundMusic("assets/sounds/background.wav", BACKGROUND_VOLUME);

    // Measure real elapsed time so gameplay does not depend on frame rate.
    Clock frameClock;

    // Main game loop
    while (window.isOpen()) {
		const float deltaTime = std::min(frameClock.restart().asSeconds(), MAX_FRAME_TIME);

        // Create an event object to handle user input
        Event event;

        // Check for user input events since the last iteration of the loop
        while (window.pollEvent(event)) {
            // Did the user click the close button on the window?
            if (event.type == Event::Closed) {
                // Close the window
                window.close();
            }
            // Did the user press a key on the keyboard?
            else if (event.type == Event::KeyPressed)
            {
                // Check if the space key was pressed
                if (event.key.code == Keyboard::Space && !isMissileInFlight) {
                    
                    // Set missile in flight
                    isMissileInFlight = true;
                    
                    // Calculate initial missile position based on ship's position
                    float missileX = ship.getX() + 16;
                    float missileY = ship.getY() - 10;
                    
                    // Set missile position
                    missile.setPosition(missileX, missileY);
                    // Play shoot sound when missile is fired
                    soundManager.playShootSound();
                }
            }
        }

        // Update ship's position based on user input
        moveShip(ship, deltaTime);

        

        // Check for collisions between the missile and the aliens
        if (isMissileInFlight) {
            // Check if missile hit an alien
            bool hitSquad = squad.checkSquadCollision(missile, window);
            // If the missile hit an alien...
            if (hitSquad) {
                
                // Set the missile position offscreen
                missile.setPosition(OFFSCREEN_POSITION_X, OFFSCREEN_POSITION_Y);
                // Display hit message
                cout << "Hit!" << endl;
                // Set missile in flight to false
                isMissileInFlight = false;
                // Play hit sound when missile hits an alien
                soundManager.playHitSound();
            }
        }

        // Clear the window
        window.clear();

        // Draw background first
        background.draw(window);

        // Draw the ship
        ship.draw(window);

        // Draw the missile
        missile.draw(window);

        // Draw the squad of aliens
        squad.drawSquad(window);

        // Move the squad of aliens
        squad.moveSquad(deltaTime);

        // Fire missile from a random alien
        squad.fire(ship, window, deltaTime);

        // Check for collisions between the ship and the aliens
        squad.checkShipCollision(ship, window);

        // Check if the missile is out of bounds
        squad.checkMissileOutOfBounds();



        // Check if the squad has reached the bottom of the screen
        squad.checkSquadPosition(ship, window);

        // Check if the squad is empty
        if (squad.isSquadEmpty()) {
			// End the game if the squad is empty
			squad.endGame(window);
		}

        // Move missile upwards if it's in flight
        if (isMissileInFlight) {

            missile.move(0, -MISSILE_SPEED * deltaTime);
            // Check if missile is out of bounds
            if (missile.getY() < -10) {
				isMissileInFlight = false;
			}
        }

        // End the current frame
        window.display();

    } // End body of animation loop

    // Exit the program
    return 0;
}
