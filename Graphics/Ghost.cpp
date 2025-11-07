#include "Ghost.h"
#include "PacmanNode.h"
#include "CompareNodes.h"
#include "Definitions.h"
#include <vector>
#include <queue>
#include <Windows.h>
#include <gl/GL.h>
#include <gl/GLU.h>
#include "glut.h"

Ghost::Ghost(int startRow, int startCol, double r, double g, double b, int id)
{
    currentRow = startRow;
    currentCol = startCol;
    colorR = r;
    colorG = g;
    colorB = b;
    ghostId = id;
    lastPacmanRow = startRow;
    lastPacmanCol = startCol;
}

Ghost::~Ghost()
{
    //No dynamic memory to clean up - we keep this empty. 
}

bool Ghost::isValidMove(int maze[][25], int row, int col, int mazeSize) const
{
    return (row >= 0 && row < mazeSize &&
        col >= 0 && col < mazeSize &&
        maze[row][col] != 1); // 1 = WALL
}

int Ghost::findPathWithAStar(int maze[][25], int targetRow, int targetCol, int mazeSize)
{
    std::priority_queue<PacmanNode*, std::vector<PacmanNode*>, CompareNodes> openList;
    std::vector<PacmanNode*> closedList;

    //Create start node
    PacmanNode* startNode = new PacmanNode(currentRow, currentCol);
    startNode->calculateHeuristic(targetRow, targetCol);
    startNode->setG(0);

    openList.push(startNode);

    // Direction arrays for 4-directional movement
    int deltaRow[] = { 0, -1, 1, 0 }; // right, up, down, left
    int deltaCol[] = { 1, 0, 0, -1 };

    while (!openList.empty())
    {
        // Get node with lowest F value
        PacmanNode* current = openList.top();
        openList.pop();

        // Check if we reached the target
        if (current->isAt(targetRow, targetCol))
        {
            int direction = getDirectionFromPath(current);

            // Clean up memory
            delete current;
            while (!openList.empty())
            {
                delete openList.top();
                openList.pop();
            }
            for (auto node : closedList)
                delete node;

            return direction;
        }

        //Add current to closed list
        closedList.push_back(current);

        //Check all 4 neighbors
        for (int dir = 0; dir < 4; dir++)
        {
            int newRow = current->getRow() + deltaRow[dir];
            int newCol = current->getCol() + deltaCol[dir];

            if (!isValidMove(maze, newRow, newCol, mazeSize))
                continue;

            //Check if already in closed list
            bool inClosedList = false;
            for (auto closedNode : closedList)
            {
                if (closedNode->isAt(newRow, newCol))
                {
                    inClosedList = true;
                    break;
                }
            }
            if (inClosedList) continue;

            // Create neighbor node
            PacmanNode* neighbor = new PacmanNode(current, newRow, newCol);
            neighbor->calculateHeuristic(targetRow, targetCol);

            //Check if better path exists in open list
            bool foundBetter = false;
            std::vector<PacmanNode*> tempList;

            while (!openList.empty())
            {
                PacmanNode* openNode = openList.top();
                openList.pop();

                if (openNode->isAt(newRow, newCol))
                {
                    if (neighbor != nullptr && neighbor->getG() < openNode->getG())
                    {
                        // Found better path, discard old node
                        delete openNode;
                        foundBetter = true;
                    }
                    else
                    {
                        // Keep old node, discard new one
                        tempList.push_back(openNode);
                        if (neighbor != nullptr)
                        {
                            delete neighbor;
                            neighbor = nullptr;
                        }
                        foundBetter = true;
                    }
                }
                else
                {
                    tempList.push_back(openNode);
                }
            }

            // Restore open list
            for (auto node : tempList)
                openList.push(node);

            // Add neighbor if it's new or better
            if (!foundBetter && neighbor != nullptr)
                openList.push(neighbor);
            else if (foundBetter && neighbor != nullptr)
                openList.push(neighbor);
        }
    }

    //No path found,clean up and stay in place
    for (auto node : closedList)
        delete node;

    return -1; //Stay in current position
}

int Ghost::getDirectionFromPath(PacmanNode* goalNode)
{
    if (goalNode->getParent() == nullptr)
        return -1; //if already at target

    //find the first move from current position
    PacmanNode* current = goalNode;
    while (current->getParent() != nullptr &&
        current->getParent()->getParent() != nullptr)
    {
        current = current->getParent();
    }

    //Determine direction
    int deltaRow = current->getRow() - currentRow;
    int deltaCol = current->getCol() - currentCol;

    if (deltaCol == 1) return 0;// RIGHT
    else if (deltaRow == -1) return 1; //UP
    else if (deltaRow == 1) return 2;  // DOWN  
    else if (deltaCol == -1) return 3; // LEFT

    return -1; //Stay
}

void Ghost::MoveGhost(int maze[][25], int pacmanRow, int pacmanCol, int mazeSize)
{
    int direction = findPathWithAStar(maze, pacmanRow, pacmanCol, mazeSize);

    //move based on direction
    switch (direction)
    {
    case 0: // RIGHT
        if (isValidMove(maze, currentRow, currentCol + 1, mazeSize))
            currentCol++;
        break;
    case 1: // UP
        if (isValidMove(maze, currentRow - 1, currentCol, mazeSize))
            currentRow--;
        break;
    case 2: // DOWN
        if (isValidMove(maze, currentRow + 1, currentCol, mazeSize))
            currentRow++;
        break;
    case 3: // LEFT
        if (isValidMove(maze, currentRow, currentCol - 1, mazeSize))
            currentCol--;
        break;
    }
}

void Ghost::Show() const
{
    glColor3d(colorR, colorG, colorB);

    //Drawing ghost body:
    glBegin(GL_POLYGON);
    glVertex2d(currentCol + 0.1, currentRow + 0.1);
    glVertex2d(currentCol + 0.9, currentRow + 0.1);
    glVertex2d(currentCol + 0.9, currentRow + 0.7);
    glVertex2d(currentCol + 0.8, currentRow + 0.9);
    glVertex2d(currentCol + 0.6, currentRow + 0.7);
    glVertex2d(currentCol + 0.4, currentRow + 0.9);
    glVertex2d(currentCol + 0.2, currentRow + 0.7);
    glVertex2d(currentCol + 0.1, currentRow + 0.9);
    glVertex2d(currentCol + 0.1, currentRow + 0.7);
    glEnd();

    //Drawing eyes:
    glColor3d(1, 1, 1);
    glBegin(GL_POLYGON);
    glVertex2d(currentCol + 0.25, currentRow + 0.3);
    glVertex2d(currentCol + 0.35, currentRow + 0.3);
    glVertex2d(currentCol + 0.35, currentRow + 0.5);
    glVertex2d(currentCol + 0.25, currentRow + 0.5);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2d(currentCol + 0.65, currentRow + 0.3);
    glVertex2d(currentCol + 0.75, currentRow + 0.3);
    glVertex2d(currentCol + 0.75, currentRow + 0.5);
    glVertex2d(currentCol + 0.65, currentRow + 0.5);
    glEnd();

    //Draw pupils:
    glColor3d(0, 0, 0); 
    glBegin(GL_POLYGON);
    glVertex2d(currentCol + 0.28, currentRow + 0.35);
    glVertex2d(currentCol + 0.32, currentRow + 0.35);
    glVertex2d(currentCol + 0.32, currentRow + 0.45);
    glVertex2d(currentCol + 0.28, currentRow + 0.45);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2d(currentCol + 0.68, currentRow + 0.35);
    glVertex2d(currentCol + 0.72, currentRow + 0.35);
    glVertex2d(currentCol + 0.72, currentRow + 0.45);
    glVertex2d(currentCol + 0.68, currentRow + 0.45);
    glEnd();
}