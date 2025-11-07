#pragma once
#include "Definitions.h"
#include <vector>
#include <utility>
#include <set>

class PacmanNode;
class Ghost;

/**
 * Pacman class - Player character that uses Limited-Depth BFS for decision making
 * Strategy: If ghosts nearby, escape using BFS. Otherwise, go to nearest coin.
 */
class Pacman
{
private:
    int currentRow, currentCol;// Current position
    std::vector<std::pair<int, int>> positionHistory; // History of recent positions
    int oscillationCounter; // Counter to detect stuck patterns
    int randomMoveCounter;     // Counter for random moves to break patterns
    static const int HISTORY_SIZE = 8; //Number of positions to remember

    /**
     * Check if position is valid for movement
     */
    bool isValidMove(int maze[][25], int row, int col, int mazeSize) const;

    /**
     * Find closest ghost and return its distance
     * @param ghosts - array of ghost pointers
     * @param closestGhostRow - output parameter for closest ghost row
     * @param closestGhostCol - output parameter for closest ghost column
     * @return distance to closest ghost
     */
    int findClosestGhost(Ghost* ghosts[3], int& closestGhostRow, int& closestGhostCol) const;

    /**
     * Find closest coin using simple search
     * @param maze - the game maze
     * @param mazeSize - size of maze
     * @param coinRow - output parameter for coin row
     * @param coinCol - output parameter for coin column
     * @return true if coin found, false otherwise
     */
    bool findClosestCoin(int maze[][25], int mazeSize, int& coinRow, int& coinCol) const;

    /**
     * Limited-Depth BFS to escape from ghosts
     * @param maze - the game maze
     * @param mazeSize - size of maze
     * @param ghostRow - ghost row position to escape from
     * @param ghostCol - ghost column position to escape from
     * @return best direction to move (0=right, 1=up, 2=down, 3=left, -1=stay)
     */
    int escapeWithLimitedBFS(int maze[][25], int mazeSize, int ghostRow, int ghostCol);

    /**
     * BFS to find path to target (coin)
     * @param maze - the game maze
     * @param mazeSize - size of maze
     * @param targetRow - target row
     * @param targetCol - target column
     * @return direction to move towards target
     */
    int moveTowardsCoin(int maze[][25], int mazeSize, int targetRow, int targetCol);

    /**
     * Calculate Manhattan distance between two points
     */
    int manhattanDistance(int row1, int col1, int row2, int col2) const;

    /**
     * Get direction that moves away from a specific ghost
     * @param ghostRow - ghost row position
     * @param ghostCol - ghost column position
     * @return best direction to move away from ghost
     */
    int getOppositeDirection(int ghostRow, int ghostCol) const;

    /**
     * Calculate danger score for a position considering all ghosts
     * @param maze - the game maze
     * @param row - position row
     * @param col - position column
     * @param ghosts - array of ghost pointers
     * @param mazeSize - size of maze
     * @return danger score (lower is safer)
     */
    double calculateDangerScore(int maze[][25], int row, int col, Ghost* ghosts[3], int mazeSize) const;

    /**
     * Detect if Pacman is oscillating - moving in patterns.
     * @return true if oscillation detected
     */
    bool isOscillating() const;

    /**
     * Get a random valid direction to break the patterns
     * @param maze - the game maze
     * @param mazeSize - size of maze
     * @return random valid direction
     */
    int getRandomDirection(int maze[][25], int mazeSize);

public:
    /**
     * Constructor:
     * @param startRow - starting row position
     * @param startCol - starting column position
     */
    Pacman(int startRow, int startCol);

    /**
     * Destructor
     */
    ~Pacman();

    // Getters
    int getRow() const { return currentRow; }
    int getCol() const { return currentCol; }

    /**
     * Main AI decision making function - move Pacman intelligently
     * Uses Limited-Depth BFS for escaping and pathfinding to coins
     * @param maze - the game maze
     * @param ghosts - array of ghost pointers
     * @param mazeSize - size of maze
     */
    void MovePacman(int maze[][25], Ghost* ghosts[3], int mazeSize);

    /**
     * Render Pacman with OpenGL
     */
    void Show() const;
};