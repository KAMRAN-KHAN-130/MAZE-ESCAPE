# Maze Escape 🎮

## About the Project
Maze Escape is a 2D maze adventure game developed using C++ and SFML. The player must explore different mazes, collect all three keys, avoid walls and reach the exit before time runs out.

The game contains five levels, with each level offering a different maze challenge.

## Game Features

- Five playable levels.
- Home screen and level selection menu.
- Three keys to collect in each level.
- Locked exit that opens after collecting all keys.
- Three hearts for the player.
- Three-minute timer for each level.
- Wall collision detection.
- Pause and resume functionality.
- Background music and sound effects.
- Win and Game Over screens.
- Increasing maze difficulty across levels.

## Game Controls

| Key | Action |
|---|---|
| Arrow Keys | Move the player |
| P | Pause / Resume |
| R | Restart the level |
| H | Return to Home |
| N | Next level |

## Technologies Used

- **Programming Language:** C++
- **Graphics Library:** SFML 3
- **Build System:** CMake
- **IDE:** Visual Studio Code

## Project Structure

```text
MazeEscape/
│
├── src/
│   ├── main.cpp
│   ├── Game.cpp
│   └── Game.hpp
│
├── sounds/
│   └── background.ogg
│
├── CMakeLists.txt
├── .gitignore
└── README.md
```

## Requirements

- C++17 compatible compiler
- SFML 3
- CMake
- Visual Studio Code (recommended)

## How to Build and Run

Open the project folder in VS Code and open the terminal.

Configure the project:

```bash
cmake -S . -B build
```

Build the game:

```bash
cmake --build build
```

Run the game:

```bash
./build/MazeEscape.exe
```

## Objective

Collect all three keys in each level, avoid hitting maze walls, and reach the unlocked exit before the timer reaches zero.

**Enjoy playing Maze Escape!**
