# PixelQuest – A 2D Terminal Game (Task 3)

PixelQuest is a terminal-based 2D grid game developed using C++. This is the third version of the game, introducing basic physics, gravity, jumping, and platform-based movement.

## Features

- 10×10 game grid
- Player movement using A and D keys
- Player class with position, vertical velocity, and grounded state
- Gravity system that pulls the player downward
- Jumping mechanics using the J key
- Jump only when the player is on the ground or a platform
- Platform-based gameplay and landing detection
- Collision detection with obstacles and platforms
- 5–8 randomly generated obstacles
- 3 lives system – lose one life when hitting an obstacle
- Game over when all 3 lives are lost
- Boundary checking to prevent movement outside the grid
- Move counter and lives counter displayed during gameplay
- Goal-based gameplay
- Win condition when the player reaches the goal
- Fixed game update loop with a 150 ms tick rate
- Quit option using Q

## Technologies Used

- C++
- Object-Oriented Programming (OOP)
- Standard Template Library (STL)
- Vectors and Structures
- Random Number Generation
- Windows Console API

## Controls

| Key | Action |
|---|---|
| A | Move Left |
| D | Move Right |
| J | Jump |
| Q | Quit |

## Game Symbols

- `@` – Player
- `X` – Obstacle
- `#` – Platform
- `G` – Goal
- `.` – Empty space

## Physics

- Gravity: 1 unit per tick
- Jump velocity: -4
- Maximum falling speed: 3
- Game tick rate: 150 milliseconds
