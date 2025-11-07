#pragma once

/**
 * Global definitions and constants for the Pacman AI game
 */

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Maze cell types
const int WALL = 1;
const int SPACE = 0;
const int COIN = 2;
const int PACMAN_CELL = 3;
const int GHOST_CELL = 4;

// Movement directions
const int RIGHT = 0;
const int UP = 1;
const int DOWN = 2;
const int LEFT = 3;
const int STAY = -1;

// Game constants
const int MAZE_SIZE = 25;
const int NUM_GHOSTS = 3;

// AI parameters
const int MAX_BFS_DEPTH = 8;
const int GHOST_DANGER_DISTANCE = 5;

// Colors
namespace Colors
{
    // Pacman colors
    const double WALL_R = 0.0, WALL_G = 0.0, WALL_B = 1.0;        // Blue walls
    const double BACKGROUND_R = 0.0, BACKGROUND_G = 0.0, BACKGROUND_B = 0.0; // Black background
    const double COIN_R = 1.0, COIN_G = 1.0, COIN_B = 0.0;        // Yellow coins
    const double PACMAN_R = 1.0, PACMAN_G = 1.0, PACMAN_B = 0.0;  // Yellow Pacman

    // Ghost colors
    const double GHOST_RED_R = 1.0, GHOST_RED_G = 0.0, GHOST_RED_B = 0.0;     // Red ghost
    const double GHOST_PINK_R = 1.0, GHOST_PINK_G = 0.5, GHOST_PINK_B = 1.0;  // Pink ghost
    const double GHOST_CYAN_R = 0.0, GHOST_CYAN_G = 1.0, GHOST_CYAN_B = 1.0;  // Blue ghost
}