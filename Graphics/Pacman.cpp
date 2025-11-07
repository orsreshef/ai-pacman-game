#include "Pacman.h"
#include "Ghost.h"
#include "PacmanNode.h"
#include "Definitions.h"
#include <vector>
#include <queue>
#include <climits>
#include <cmath>
#include <set>
#include <algorithm>
#include <Windows.h>
#include <gl/GL.h>
#include <gl/GLU.h>
#include "glut.h"

Pacman::Pacman(int startRow, int startCol)
{
    currentRow = startRow;
    currentCol = startCol;
    oscillationCounter = 0;
    randomMoveCounter = 0;
    positionHistory.clear();
    positionHistory.push_back(std::make_pair(startRow, startCol));
}

Pacman::~Pacman()
{
    //No dynamic memory to clean up-we keep this empty. 
}

bool Pacman::isValidMove(int maze[][25], int row, int col, int mazeSize) const
{
    return (row >= 0 && row < mazeSize &&
        col >= 0 && col < mazeSize &&
        maze[row][col] != 1); // 1 = WALL
}

int Pacman::findClosestGhost(Ghost* ghosts[3], int& closestGhostRow, int& closestGhostCol) const
{
    int minDistance = INT_MAX;

    for (int i = 0; i < 3; i++)
    {
        int distance = manhattanDistance(currentRow, currentCol,
            ghosts[i]->getRow(), ghosts[i]->getCol());
        if (distance < minDistance)
        {
            minDistance = distance;
            closestGhostRow = ghosts[i]->getRow();
            closestGhostCol = ghosts[i]->getCol();
        }
    }
    return minDistance;
}

bool Pacman::findClosestCoin(int maze[][25], int mazeSize, int& coinRow, int& coinCol) const
{
    int minDistance = INT_MAX;
    bool foundCoin = false;

    for (int i = 0; i < mazeSize; i++)
    {
        for (int j = 0; j < mazeSize; j++)
        {
            if (maze[i][j] == 2) //2 = COIN
            {
                int distance = manhattanDistance(currentRow, currentCol, i, j);
                if (distance < minDistance)
                {
                    minDistance = distance;
                    coinRow = i;
                    coinCol = j;
                    foundCoin = true;
                }
            }
        }
    }
    return foundCoin;
}


int Pacman::manhattanDistance(int row1, int col1, int row2, int col2) const
{
    return abs(row1 - row2) + abs(col1 - col2);
}


int Pacman::escapeWithLimitedBFS(int maze[][25], int mazeSize, int ghostRow, int ghostCol)
{
    std::queue<PacmanNode*> bfsQueue;
    std::vector<std::vector<bool>> visited(mazeSize, std::vector<bool>(mazeSize, false));

    //Create start node
    PacmanNode* startNode = new PacmanNode(currentRow, currentCol);
    startNode->setDepth(0);
    bfsQueue.push(startNode);
    visited[currentRow][currentCol] = true;

    //direction arrays
    int deltaRow[] = { 0, -1, 1, 0 }; //right, up, down, left
    int deltaCol[] = { 1, 0, 0, -1 };

    int bestDirection = -1;
    double maxScore = -1000; 

    while (!bfsQueue.empty())
    {
        PacmanNode* current = bfsQueue.front();
        bfsQueue.pop();

        //calculate score for this position (distance from target ghost + openness)
        int distanceFromGhost = manhattanDistance(current->getRow(), current->getCol(),
            ghostRow, ghostCol);

        //count "open" neighbors to prefer open areas
        int openNeighbors = 0;
        for (int dir = 0; dir < 4; dir++)
        {
            int checkRow = current->getRow() + deltaRow[dir];
            int checkCol = current->getCol() + deltaCol[dir];
            if (isValidMove(maze, checkRow, checkCol, mazeSize))
                openNeighbors++;
        }

        //Score = distance from ghost + bonus for open areas
        double score = distanceFromGhost + (openNeighbors * 0.5);

        if (score > maxScore)
        {
            maxScore = score;

            //find the first move that leads to this good position
            PacmanNode* pathNode = current;
            while (pathNode->getParent() != nullptr &&
                pathNode->getParent()->getParent() != nullptr)
            {
                pathNode = pathNode->getParent();
            }

            if (pathNode->getParent() != nullptr)//pathNode is the first step
            {
                int deltaR = pathNode->getRow() - currentRow;
                int deltaC = pathNode->getCol() - currentCol;

                if (deltaC == 1) bestDirection = 0;  // RIGHT
                else if (deltaR == -1) bestDirection = 1; // UP
                else if (deltaR == 1) bestDirection = 2; // DOWN
                else if (deltaC == -1) bestDirection = 3;// LEFT
            }
        }

        if (current->getDepth() >= MAX_BFS_DEPTH)
        {
            delete current;
            continue;
        }

        //to expand neighbors:
        for (int dir = 0; dir < 4; dir++)
        {
            int newRow = current->getRow() + deltaRow[dir];
            int newCol = current->getCol() + deltaCol[dir];

            if (isValidMove(maze, newRow, newCol, mazeSize) &&
                !visited[newRow][newCol])
            {
                visited[newRow][newCol] = true;
                PacmanNode* neighbor = new PacmanNode(current, newRow, newCol);
                bfsQueue.push(neighbor);
            }
        }
        delete current;
    }

    //clean up remaining nodes:
    while (!bfsQueue.empty())
    {
        delete bfsQueue.front();
        bfsQueue.pop();
    }
    return bestDirection;
}



int Pacman::moveTowardsCoin(int maze[][25], int mazeSize, int targetRow, int targetCol)
{
    //Simple "greedy" approach: move in direction that reduces Manhattan distance
    int bestDirection = -1;
    int minDistance = manhattanDistance(currentRow, currentCol, targetRow, targetCol);

    //direction arrays:
    int deltaRow[] = { 0, -1, 1, 0 }; //right, up, down, left
    int deltaCol[] = { 1, 0, 0, -1 };

    for (int dir = 0; dir < 4; dir++)
    {
        int newRow = currentRow + deltaRow[dir];
        int newCol = currentCol + deltaCol[dir];

        if (isValidMove(maze, newRow, newCol, mazeSize))
        {
            int newDistance = manhattanDistance(newRow, newCol, targetRow, targetCol);
            if (newDistance < minDistance)
            {
                minDistance = newDistance;
                bestDirection = dir;
            }
        }
    }
    return bestDirection;
}


int Pacman::getOppositeDirection(int ghostRow, int ghostCol) const
{
    //calculate vector from ghost to Pacman
    int deltaRow = currentRow - ghostRow;
    int deltaCol = currentCol - ghostCol;

    //direction arrays:
    int deltaRowDir[] = { 0, -1, 1, 0 }; //right, up, down, left
    int deltaColDir[] = { 1, 0, 0, -1 };

    int bestDirection = -1;
    double maxAlignment = -2;

    //check each direction:
    for (int dir = 0; dir < 4; dir++)
    {
        //calculate alignment:
        double alignment = deltaRow * deltaRowDir[dir] + deltaCol * deltaColDir[dir];

        //to normalize:
        double distance = sqrt(deltaRow * deltaRow + deltaCol * deltaCol);
        if (distance > 0)
            alignment /= distance;

        if (alignment > maxAlignment)
        {
            maxAlignment = alignment;
            bestDirection = dir;
        }
    }
    return bestDirection;
}


double Pacman::calculateDangerScore(int maze[][25], int row, int col, Ghost* ghosts[3], int mazeSize) const
{
    double totalDanger = 0.0;

    //calculate distance from all ghosts
    for (int i = 0; i < 3; i++)
    {
        int distance = manhattanDistance(row, col, ghosts[i]->getRow(), ghosts[i]->getCol());
        //higher danger if ghost is closer
        if (distance > 0)
            totalDanger += 1.0 / distance;
        else
            totalDanger += 1000.0; //in order to be "very high danger" if on same position
    }

    //count open neighbors:
    int deltaRow[] = { 0, -1, 1, 0 }; //right, up, down, left
    int deltaCol[] = { 1, 0, 0, -1 };
    int openNeighbors = 0;

    for (int dir = 0; dir < 4; dir++)
    {
        int checkRow = row + deltaRow[dir];
        int checkCol = col + deltaCol[dir];
        if (isValidMove(maze, checkRow, checkCol, mazeSize))//prefer more open areas
            openNeighbors++;
    }
    //this is like "penalty" if having fewer escape routes
    double opennessPenalty = (4 - openNeighbors) * 0.1;
    return totalDanger + opennessPenalty;
}


// we wrote this function in order to detect pattern in the moves of pacman and ghosts in order to break infinity loops.
bool Pacman::isOscillating() const
{
    if (positionHistory.size() < 4) //so need at least 4 positions to detect pattern
        return false;

    int historySize = (int)positionHistory.size();

    //to check for 2-position (A->B->A->B):
    if (historySize >= 4)
    {
        auto pos1 = positionHistory[historySize - 1]; //Current
        auto pos2 = positionHistory[historySize - 2]; //Previous
        auto pos3 = positionHistory[historySize - 3]; //2 steps ago
        auto pos4 = positionHistory[historySize - 4];  //3 steps ago

        if (pos1 == pos3 && pos2 == pos4 && pos1 != pos2)
        {
            return true; //A->B->A->B pattern detected
        }
    }

    //check for 3-position cycles (A->B->C->A->B->C)
    if (historySize >= 6)
    {
        auto pos1 = positionHistory[historySize - 1];
        auto pos2 = positionHistory[historySize - 2];
        auto pos3 = positionHistory[historySize - 3];
        auto pos4 = positionHistory[historySize - 4];
        auto pos5 = positionHistory[historySize - 5];
        auto pos6 = positionHistory[historySize - 6];

        if (pos1 == pos4 && pos2 == pos5 && pos3 == pos6)
        {
            return true;//A->B->C->A->B->C pattern detected
        }
    }

    //to check if stuck in small area:
    std::set<std::pair<int, int>> uniquePositions;
    int recentMoves = (historySize < 6) ? historySize : 6;

    for (int i = historySize - recentMoves; i < historySize; i++)
    {
        uniquePositions.insert(positionHistory[i]);
    }
    if (uniquePositions.size() <= 3 && recentMoves >= 6)
    {
        return true;
    }
    return false;
}

//this function is used after detecting infinity loops in pacman and ghosts moves:
int Pacman::getRandomDirection(int maze[][25], int mazeSize)
{
    int deltaRow[] = { 0, -1, 1, 0 }; //right, up, down, left
    int deltaCol[] = { 1, 0, 0, -1 };
    std::vector<int> validDirections;

    //to get all valid directions
    for (int dir = 0; dir < 4; dir++)
    {
        int newRow = currentRow + deltaRow[dir];
        int newCol = currentCol + deltaCol[dir];

        if (isValidMove(maze, newRow, newCol, mazeSize))
        {
            validDirections.push_back(dir);
        }
    }
    if (validDirections.empty())
        return -1;
    //return random valid direction
    return validDirections[rand() % validDirections.size()];
}


void Pacman::MovePacman(int maze[][25], Ghost* ghosts[3], int mazeSize)
{
    // Store current position in history:
    positionHistory.push_back(std::make_pair(currentRow, currentCol));

    //keep only recent history
    if (positionHistory.size() > HISTORY_SIZE)
    {
    positionHistory.erase(positionHistory.begin());
    }

    //check for oscillation patterns:
    if (isOscillating())
    {
        oscillationCounter++;
    }
    else
    {
        oscillationCounter = 0;
    }

    //check if any ghost is within BFS range:
    bool ghostInDanger = false;
    for (int i = 0; i < 3; i++)
    {
        int distance = manhattanDistance(currentRow, currentCol,
            ghosts[i]->getRow(), ghosts[i]->getCol());
        if (distance <= MAX_BFS_DEPTH)
        {
            ghostInDanger = true;
            break;
        }
    }
    int direction = -1;
    //If oscillating for too long use random movement:
    if (oscillationCounter >= 2 || randomMoveCounter > 0)
    {
        direction = getRandomDirection(maze, mazeSize);

        if (randomMoveCounter > 0)
            randomMoveCounter--;
        else
            randomMoveCounter = 3;

        oscillationCounter = 0; 
        positionHistory.clear(); //clear history
        positionHistory.push_back(std::make_pair(currentRow, currentCol));
    }
    else if (ghostInDanger)
    {
        //Ghost in range - use smart escape strategy.
        double bestScore = 10000;

        int deltaRow[] = { 0, -1, 1, 0 }; //right, up, down, left
        int deltaCol[] = { 1, 0, 0, -1 };
        //check all possible moves and their safety
        for (int dir = 0; dir < 4; dir++)
        {
            int newRow = currentRow + deltaRow[dir];
            int newCol = currentCol + deltaCol[dir];
            if (isValidMove(maze, newRow, newCol, mazeSize))
            {
                double dangerScore = calculateDangerScore(maze, newRow, newCol, ghosts, mazeSize);

                for (int i = 0; i < (int)positionHistory.size(); i++)
                {
                    if (positionHistory[i].first == newRow && positionHistory[i].second == newCol)
                    {
                        double penalty = 2.0 / ((int)positionHistory.size() - i);
                        dangerScore += penalty;
                    }
                }
                if (dangerScore < bestScore)
                {
                    bestScore = dangerScore;
                    direction = dir;
                }
            }
        }
    }
    else
    {
        //if no ghost is near, collect coins
        int coinRow, coinCol;
        if (findClosestCoin(maze, mazeSize, coinRow, coinCol))
        {
            direction = moveTowardsCoin(maze, mazeSize, coinRow, coinCol);
        }
    }

    if (direction == -1)
    {
        int deltaRow[] = { 0, -1, 1, 0 }; //right, up, down, left
        int deltaCol[] = { 1, 0, 0, -1 };
        double bestScore = 10000;

        for (int dir = 0; dir < 4; dir++)
        {
            int newRow = currentRow + deltaRow[dir];
            int newCol = currentCol + deltaCol[dir];

            if (isValidMove(maze, newRow, newCol, mazeSize))
            {
                double dangerScore = calculateDangerScore(maze, newRow, newCol, ghosts, mazeSize);

                //add penalty for recently visited positions
                for (int i = 0; i < (int)positionHistory.size(); i++)
                {
                    if (positionHistory[i].first == newRow && positionHistory[i].second == newCol)
                    {
                        dangerScore += 1.0;
                    }
                }

                if (dangerScore < bestScore)
                {
                    bestScore = dangerScore;
                    direction = dir;
                }
            }
        }
    }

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


void Pacman::Show() const
{
    //Drawing Pacman:
    glColor3d(1, 1, 0); // Yellow

    glBegin(GL_POLYGON);
    for (int angle = 30; angle <= 330; angle += 10)
    {
        double x = currentCol + 0.5 + 0.35 * cos(angle * M_PI / 180);
        double y = currentRow + 0.5 + 0.35 * sin(angle * M_PI / 180);
        glVertex2d(x, y);
    }
    glEnd();

    //Draw eye
    glColor3d(0, 0, 0);
    glBegin(GL_POLYGON);
    glVertex2d(currentCol + 0.4, currentRow + 0.3);
    glVertex2d(currentCol + 0.5, currentRow + 0.3);
    glVertex2d(currentCol + 0.5, currentRow + 0.4);
    glVertex2d(currentCol + 0.4, currentRow + 0.4);
    glEnd();
}