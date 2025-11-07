# AI Pacman Game - A* vs Limited BFS
An advanced AI-powered Pacman game implementing classic pathfinding algorithms where intelligent ghosts hunt Pacman using A* algorithm while Pacman escapes using Limited-Depth BFS with anti-oscillation mechanisms.

## Project Overview
This project is an AI-driven Pacman game where:
- **3 Ghost AI agents** chase Pacman using A* pathfinding algorithm.
- **Pacman AI** uses Limited-Depth BFS to escape ghosts and collect coins.
- **No human interaction** during gameplay it's AI vs AI
- **Dynamic maze generation** ensures connectivity between all game entities
- **Anti-oscillation system** prevents infinite loops and deadlocks

### Game Objective
- **Ghosts**: Catch Pacman by reaching his position
- **Pacman**: Avoid ghosts while collecting coins in the maze
- **Victory Conditions**: 
  - **Pacman wins** by collecting all coins before being caught
  - **Ghosts win** by catching Pacman
  - **Infinite Loop**: If Pacman cannot be caught but cannot collect all coins. My teacher, Victor, confirmed this.
- **Infinite Loop Scenarios**: If the game enters a repetitive pattern where ghosts cannot catch Pacman, this counts as a Pacman victory
- **Manual Restart**: Press SPACE BAR to restart with a new game


## Game Mechanics:
### Pacman Behavior
- Uses **Limited-Depth BFS** (depth = 8) to evaluate escape routes
- **Danger Detection**: Switches to "escape mode" when ghosts are within 8 tiles
- **Coin Collection**: Moves toward nearest coin when no immediate danger
- **Anti-Oscillation**: Detects movement patterns and breaks them with random moves

### Ghost Behavior
Each ghost using A* pathfinding algorithm - Direct Pursuer.
   - Targets Pacman's current position directly
   - Uses A* to find shortest path

   
## AI Algorithms Implemented:
### A* Algorithm (Ghosts)
- **Heuristic**: Manhattan Distance
- **Cost Function**: F = G + H where:
  - G = Distance from start
  - H = Manhattan distance to target
- **Priority Queue**: Min-heap based on F values
- **Path Reconstruction**: Backtracks from goal to determine first move

### Limited-Depth BFS (Pacman)
- **Search Depth**: Maximum 8 levels
- **Evaluation Criteria**: Distance from ghosts + area openness
- **Fallback Strategy**: If no safe path found, uses directional escape
- **Memory System**: Tracks recent positions to avoid revisiting

### Anti-Oscillation System
- **Pattern Detection**: Identifies A→B→A→B and A→B→C→A→B→C patterns
- **History Tracking**: Maintains 8-position movement history
- **Break Mechanism**: 3 random moves when oscillation detected
- **Penalty System**: Discourages returning to recent positions

## Project Structure:
```
AI-Pacman/
├── main.cpp              # Main game loop and OpenGL rendering
├── Pacman.h              # Pacman class declaration
├── Pacman.cpp            # Pacman AI implementation
├── Ghost.h               # Ghost class declaration  
├── Ghost.cpp             # Ghost AI implementation
├── PacmanNode.h          # Node class for pathfinding algorithms
├── CompareNodes.h        # Priority queue comparator for A*
├── Definitions.h         # Global constants and color definitions
├── glut.h               # GLUT library header
├── freeglut.lib         # GLUT library binary
├── freeglut.dll         # GLUT runtime library
└── README.md            # README file
```


### Core Classes:
#### `Pacman` Class
- **Movement Logic**: `MovePacman()` - Main AI decision making
- **Pathfinding**: `escapeWithLimitedBFS()` - BFS implementation
- **Pattern Detection**: `isOscillating()` - Anti-loop mechanism
- **Coin Navigation**: `moveTowardsCoin()` - Greedy coin collection

#### `Ghost` Class  
- **Pathfinding**: `findPathWithAStar()` - A* implementation
- **Movement**: `MoveGhost()` - Execute calculated moves

#### `PacmanNode` Class
- **State Representation**: Position, costs (G, H, F), depth, parent
- **Heuristics**: `calculateHeuristic()` - Manhattan distance
- **Path Tracking**: Parent pointers for path reconstruction

## Controls:
### Keyboard Controls
- **SPACE BAR** - Restart game with new maze
- **ESC** - Exit application

### Game Information
- Console output displays:
  - Coin collection progress
  - Game over conditions (victory/defeat)
  - Maze generation attempts


## Prerequisites:
### Development Environment
- **Visual Studio 2022** (Community/Professional/Enterprise)
- **C++ Development Tools** installed
- **Windows 10/11** 

### Required Libraries
- **OpenGL** 
- **GLU** (OpenGL Utility Library)
- **GLUT** (OpenGL Utility Toolkit) - included in project
