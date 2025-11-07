#pragma once

class PacmanNode;

/**
 * Ghost class - AI entity that chases Pacman using A* pathfinding algorithm
 * Each ghost has its own color and uses A* to find optimal path to Pacman
 */
class Ghost
{
private:
    int currentRow, currentCol; // Current position
    double colorR, colorG, colorB; // Ghost color 
    int ghostId; // Unique ID for each ghost (0, 1, 2)
    int lastPacmanRow, lastPacmanCol; // Pacman's previous position for prediction

    
    /**
     * Check if position is valid for movement (not wall and within bounds)
     */
    bool isValidMove(int maze[][25], int row, int col, int mazeSize) const;


    /**
     * A* pathfinding algorithm implementation
     * @param maze - the game maze
     * @param targetRow - target row position
     * @param targetCol - target column position
     * @param mazeSize - size of the maze
     * @return next direction to move (0=right, 1=up, 2=down, 3=left, -1=stay)
     */
    int findPathWithAStar(int maze[][25], int targetRow, int targetCol, int mazeSize);

  
    /**
     * Reconstruct path from A* result and return first move direction 
     */
    int getDirectionFromPath(PacmanNode* goalNode);

    
public:
    /**
     * Constructor
     * @param startRow - starting row position
     * @param startCol - starting column position
     * @param r, g, b - RGB color values for the ghost
     * @param id - unique ghost ID
     */
    Ghost(int startRow, int startCol, double r, double g, double b, int id);

    /**
     * Destructor
     */
    ~Ghost();

    // Getters:
    int getRow() const { return currentRow; }
    int getCol() const { return currentCol; }

    /**
     * Move the ghost towards Pacman using A* algorithm.
     * @param maze - the game maze
     * @param pacmanRow - Pacman's current row
     * @param pacmanCol - Pacman's current column
     * @param mazeSize - size of the maze
     */
    void MoveGhost(int maze[][25], int pacmanRow, int pacmanCol, int mazeSize);

    /**
     * Render the ghost with OpenGL
     */
    void Show() const;
};