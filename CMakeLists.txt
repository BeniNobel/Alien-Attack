cmake_minimum_required(VERSION 3.20)

project(AlienAttack LANGUAGES CXX)

find_package(SFML 2.5 REQUIRED COMPONENTS graphics window system audio network)

add_executable(app
    src/Alien.cpp
    src/MainMenu.cpp
    src/Pixie.cpp
    src/Sound.cpp
    src/Squad.cpp
    src/game.cpp
    src/gameFunctions.cpp
)

target_compile_features(app PRIVATE cxx_std_23)
target_include_directories(app PRIVATE include)
target_link_libraries(app PRIVATE
    sfml-graphics
    sfml-window
    sfml-system
    sfml-audio
    sfml-network
)
