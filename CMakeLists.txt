cmake_minimum_required(VERSION 3.16)

project(MazeEscape)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System Audio)

add_executable(MazeEscape
    src/main.cpp
    src/Game.cpp
)

target_link_libraries(MazeEscape
    PRIVATE
    SFML::Audio
    SFML::Graphics
    SFML::Window
    SFML::System
)