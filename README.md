# Alien Attack

Alien Attack is a small 2D fixed-shooter game written in C++ using SFML. Move the player ship, destroy the incoming alien squad, and avoid enemy missiles while protecting your remaining lives.

## Table of Contents

- [Demo](#demo)
- [Features](#features)
- [Controls](#controls)
- [Requirements](#requirements)
- [Installation](#installation)
- [Build and Run](#build-and-run)
- [Project Structure](#project-structure)

## Demo

<!-- Replace DEMO_VIDEO_LINK with the URL of the uploaded GitHub demo video. -->
[Watch the gameplay demo](DEMO_VIDEO_LINK)

## Features

- Play, About, and Exit menu options
- Keyboard-controlled player ship
- Player and alien missile firing
- Alien and missile collision detection
- Three-life player health system
- Background music and sound effects
- Frame-rate-independent movement
- Timed alien firing cooldowns
- Automatic resource ownership with `std::unique_ptr`
- Portable CMake-based build configuration

## Controls

### Main Menu

| Key | Action |
| --- | --- |
| Up / Down | Change the selected option |
| Enter | Confirm the selected option |
| Escape | Close the game or return from the About screen |

### Gameplay

| Key | Action |
| --- | --- |
| Arrow keys | Move the ship |
| Space | Fire a missile |

## Requirements

- A C++23-compatible compiler
- CMake 3.20 or newer
- SFML 2.5 or 2.6 with the Graphics, Window, System, Audio, and Network components

> This project uses the SFML 2 API and is not currently compatible with SFML 3.

## Installation

Clone the repository and enter its directory:

```bash
git clone https://github.com/BeniNobel/alienattack-BeniNobel.git
cd alienattack-BeniNobel
```

### macOS

Install CMake and SFML 2 with Homebrew:

```bash
brew install cmake sfml@2
```

### Debian or Ubuntu

Install the compiler, CMake, and SFML development package:

```bash
sudo apt-get update
sudo apt-get install build-essential cmake libsfml-dev
```

Confirm that your distribution provides SFML 2.x rather than SFML 3 before building.

### Windows

Install a C++23-compatible compiler, CMake, and the SFML 2.x SDK. If SFML is installed outside a standard search location, pass its directory to CMake with `CMAKE_PREFIX_PATH` as shown below.

## Build and Run

Run all commands from the repository root so the executable can locate the files under `assets/`.

### Make Shortcut

On macOS or Linux:

```bash
make
./build/app
```

The Makefile automatically uses the Homebrew `sfml@2` prefix when that formula is available.

### CMake

On Linux or another system where SFML 2 is installed in a standard location:

```bash
cmake -S . -B build
cmake --build build
./build/app
```

When SFML is installed in a custom location:

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="/path/to/SFML"
cmake --build build
```

With a multi-configuration generator on Windows, build and run the Release configuration:

```powershell
cmake -S . -B build -DCMAKE_PREFIX_PATH="C:/path/to/SFML"
cmake --build build --config Release
.\build\Release\app.exe
```

To remove generated build files:

```bash
make clean
```

## Project Structure

```text
Alien Attack/
├── assets/
│   ├── fonts/
│   ├── images/
│   └── sounds/
├── include/          # Class declarations and shared constants
├── src/              # Game and class implementations
├── CMakeLists.txt    # Portable CMake build configuration
└── Makefile          # Convenience wrapper around CMake
```
