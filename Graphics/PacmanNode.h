#pragma once
#include <cmath>

/**
 * PacmanNode class - represents a state in the search space for both A* and BFS algorithms
 * Used by both Pacman (BFS) and Ghosts (A*) for pathfinding
 */
class PacmanNode
{
private:
    int row, col;   // Position in the maze
    double g;       // Cost from start (distance traveled)
    double h;       // Heuristic cost to goal
    double f;       // Total cost f = g + h (used in A*)
    int depth;      // Depth in BFS (used for limited-depth BFS)
    PacmanNode* parent;    //Parent node for path reconstruction

public:
    /**
     * Default constructor - creates start node
     */
    PacmanNode();

    /**
     * Constructor with position - used for creating specific nodes
     */
    PacmanNode(int r, int c);

    /**
     * Constructor for child node - creates a node from parent with new position
     * @param parentNode - parent node
     * @param newRow - new row position
     * @param newCol - new column position
     */
    PacmanNode(PacmanNode* parentNode, int newRow, int newCol);

    // Getters
    int getRow() const { return row; }
    int getCol() const { return col; }
    double getG() const { return g; }
    double getH() const { return h; }
    double getF() const { return f; }
    int getDepth() const { return depth; }
    PacmanNode* getParent() const { return parent; }

    // Setters
    void setG(double value) { g = value; updateF(); }
    void setH(double value) { h = value; updateF(); }
    void setParent(PacmanNode* p) { parent = p; }
    void setDepth(int d) { depth = d; }

    /**
     * Calculate Manhattan distance heuristic to target position
     * @param targetRow - target row
     * @param targetCol - target column
     */
    void calculateHeuristic(int targetRow, int targetCol);

    
    //Update F value (f = g + h) used in A* algorithm
    void updateF();

    //Equality operator - compares positions
    bool operator==(const PacmanNode& other) const;

    //check if this position is the same as given coordinates
    bool isAt(int r, int c) const;
};




// Implementation:
inline PacmanNode::PacmanNode()
{
    row = col = 0;
    g = h = f = 0;
    depth = 0;
    parent = nullptr;
}

inline PacmanNode::PacmanNode(int r, int c)
{
    row = r;
    col = c;
    g = h = f = 0;
    depth = 0;
    parent = nullptr;
}

inline PacmanNode::PacmanNode(PacmanNode* parentNode, int newRow, int newCol)
{
    row = newRow;
    col = newCol;
    parent = parentNode;

    if (parent != nullptr)
    {
        g = parent->g + 1; //each step costs 1
        depth = parent->depth + 1;
    }
    else
    {
        g = 0;
        depth = 0;
    }

    h = 0;
    updateF();
}

inline void PacmanNode::calculateHeuristic(int targetRow, int targetCol)
{
    //Manhattan distance heuristic
    h = std::abs(row - targetRow) + std::abs(col - targetCol);
    updateF();
}

inline void PacmanNode::updateF()
{
    f = g + h;
}

inline bool PacmanNode::operator==(const PacmanNode& other) const
{
    return (row == other.row && col == other.col);
}

inline bool PacmanNode::isAt(int r, int c) const
{
    return (row == r && col == c);
}