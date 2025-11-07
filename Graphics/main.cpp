//HW 3: 324064849 and 323859967
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <iostream>
#include <vector>
#include <queue>
#include <Windows.h>
#include <gl/GL.h>
#include <gl/GLU.h>
#include "glut.h"

#include "PacmanNode.h"
#include "Ghost.h"  
#include "Pacman.h"
#include "CompareNodes.h"
#include "Definitions.h"

using namespace std;

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 800;

// Game entities
int maze[MAZE_SIZE][MAZE_SIZE] = { 0 };
Pacman* pacman;
Ghost* ghosts[3];
int totalCoins = 0;
int collectedCoins = 0;
bool gameRunning = true;

//Game timing
int frameCounter = 0;
const int MOVE_FREQUENCY = 30;

/**
 * Check if two positions are connected using BFS
 */
bool IsConnected(int maze[][MAZE_SIZE], int startRow, int startCol, int endRow, int endCol)
{
    if (maze[startRow][startCol] == WALL || maze[endRow][endCol] == WALL)
        return false;

    std::vector<std::vector<bool>> visited(MAZE_SIZE, std::vector<bool>(MAZE_SIZE, false));
    std::queue<std::pair<int, int>> bfsQueue;

    bfsQueue.push({ startRow, startCol });
    visited[startRow][startCol] = true;

    int deltaRow[] = { 0, -1, 1, 0 }; // right, up, down, left
    int deltaCol[] = { 1, 0, 0, -1 };

    while (!bfsQueue.empty())
    {
        auto current = bfsQueue.front();
        bfsQueue.pop();

        if (current.first == endRow && current.second == endCol)
            return true;

        for (int dir = 0; dir < 4; dir++)
        {
            int newRow = current.first + deltaRow[dir];
            int newCol = current.second + deltaCol[dir];

            if (newRow >= 0 && newRow < MAZE_SIZE &&
                newCol >= 0 && newCol < MAZE_SIZE &&
                maze[newRow][newCol] != WALL &&
                !visited[newRow][newCol])
            {
                visited[newRow][newCol] = true;
                bfsQueue.push({ newRow, newCol });
            }
        }
    }
    return false;
}

/**
 * Force connectivity by creating paths between disconnected areas
 */
void EnsureConnectivity(int maze[][MAZE_SIZE])
{
    // Check connectivity between Pacman start and each ghost start
    int pacmanRow = 1, pacmanCol = 1;
    int ghostPositions[][2] = { {MAZE_SIZE - 2, MAZE_SIZE - 2}, {MAZE_SIZE - 2, 1}, {1, MAZE_SIZE - 2} };

    for (int i = 0; i < 3; i++)
    {
        if (!IsConnected(maze, pacmanRow, pacmanCol, ghostPositions[i][0], ghostPositions[i][1]))
        {
            // Create a simple path between them
            int currentRow = pacmanRow;
            int currentCol = pacmanCol;
            int targetRow = ghostPositions[i][0];
            int targetCol = ghostPositions[i][1];

            // Move towards target, breaking walls as needed
            while (currentRow != targetRow || currentCol != targetCol)
            {
                maze[currentRow][currentCol] = SPACE;

                // Move one step towards target
                if (currentRow < targetRow) currentRow++;
                else if (currentRow > targetRow) currentRow--;
                else if (currentCol < targetCol) currentCol++;
                else if (currentCol > targetCol) currentCol--;
            }
            maze[targetRow][targetCol] = SPACE;
        }
    }
}

/**
 * Initialize the maze with walls, spaces, and coins
 */
void InitMaze()
{
    int i, j;

    // Fill with walls initially
    for (i = 0; i < MAZE_SIZE; i++)
        for (j = 0; j < MAZE_SIZE; j++)
            maze[i][j] = WALL;

    // Create paths using improved algorithm
    for (i = 1; i < MAZE_SIZE - 1; i += 2)
    {
        for (j = 1; j < MAZE_SIZE - 1; j += 2)
        {
            maze[i][j] = SPACE;

            // Create connections with higher probability
            if (j < MAZE_SIZE - 2 && rand() % 100 < 70) 
                maze[i][j + 1] = SPACE;
            if (i < MAZE_SIZE - 2 && rand() % 100 < 70) 
                maze[i + 1][j] = SPACE;
        }
    }

    //Ensure all corner positions are accessible
    maze[1][1] = SPACE;
    maze[1][2] = SPACE;
    maze[2][1] = SPACE;
    maze[MAZE_SIZE - 2][MAZE_SIZE - 2] = SPACE;
    maze[MAZE_SIZE - 2][MAZE_SIZE - 3] = SPACE;
    maze[MAZE_SIZE - 3][MAZE_SIZE - 2] = SPACE;
    maze[MAZE_SIZE - 2][1] = SPACE;
    maze[MAZE_SIZE - 3][1] = SPACE;
    maze[MAZE_SIZE - 2][2] = SPACE;
    maze[1][MAZE_SIZE - 2] = SPACE;
    maze[1][MAZE_SIZE - 3] = SPACE;
    maze[2][MAZE_SIZE - 2] = SPACE;

    // Create additional connecting corridors
    for (i = 2; i < MAZE_SIZE - 2; i += 4)
    {
        for (j = 1; j < MAZE_SIZE - 1; j++)
        {
            if (rand() % 100 < 30) // 30% chance for horizontal corridors
                maze[i][j] = SPACE;
        }
    }

    for (j = 2; j < MAZE_SIZE - 2; j += 4)
    {
        for (i = 1; i < MAZE_SIZE - 1; i++)
        {
            if (rand() % 100 < 30) // 30% chance for vertical corridors
                maze[i][j] = SPACE;
        }
    }

    // Force connectivity between all important positions
    EnsureConnectivity(maze);

    // Add coins to all free spaces
    totalCoins = 0;
    for (i = 0; i < MAZE_SIZE; i++)
    {
        for (j = 0; j < MAZE_SIZE; j++)
        {
            if (maze[i][j] == SPACE)
            {
                maze[i][j] = COIN;
                totalCoins++;
            }
        }
    }

    // Place Pacman at starting position
    maze[1][1] = SPACE; 
    totalCoins--; 
}

/**
 * Initialize game entities (Pacman and Ghosts)
 */
void InitGameEntities()
{
    //Create Pacman at top-left corner
    pacman = new Pacman(1, 1);

    //Create 3 ghosts at different corners all using A*: 
    ghosts[0] = new Ghost(MAZE_SIZE - 2, MAZE_SIZE - 2, Colors::GHOST_RED_R, Colors::GHOST_RED_G, Colors::GHOST_RED_B, 0); 
    ghosts[1] = new Ghost(MAZE_SIZE - 2, 1, Colors::GHOST_PINK_R, Colors::GHOST_PINK_G, Colors::GHOST_PINK_B, 1);        
    ghosts[2] = new Ghost(1, MAZE_SIZE - 2, Colors::GHOST_CYAN_R, Colors::GHOST_CYAN_G, Colors::GHOST_CYAN_B, 2);       
}

/**
 * OpenGL initialization
 */
void init()
{
    srand((unsigned int)time(0));
    glClearColor(0, 0, 0, 0); //Black background
    glOrtho(0, MAZE_SIZE, MAZE_SIZE, 0, -1, 1); 

    InitMaze();
    InitGameEntities();
}

/**
 * Check if a position is valid (not a wall and within bounds)
 */
bool IsValidPosition(int row, int col)
{
    return (row >= 0 && row < MAZE_SIZE &&
        col >= 0 && col < MAZE_SIZE &&
        maze[row][col] != WALL);
}

/**
 * Calculate Manhattan distance between two points
 */
double ManhattanDistance(int row1, int col1, int row2, int col2)
{
    return abs(row1 - row2) + abs(col1 - col2);
}

/**
 * Display the maze:
 */
void ShowMaze()
{
    for (int i = 0; i < MAZE_SIZE; i++)
    {
        for (int j = 0; j < MAZE_SIZE; j++)
        {
            switch (maze[i][j])
            {
            case WALL:
                glColor3d(Colors::WALL_R, Colors::WALL_G, Colors::WALL_B);
                break;
            case SPACE:
                glColor3d(Colors::BACKGROUND_R, Colors::BACKGROUND_G, Colors::BACKGROUND_B);
                break;
            case COIN:
                glColor3d(Colors::BACKGROUND_R, Colors::BACKGROUND_G, Colors::BACKGROUND_B); // Background first
                break;
            }

            //Draw cell background:
            glBegin(GL_POLYGON);
            glVertex2d(j, i);
            glVertex2d(j + 1, i);
            glVertex2d(j + 1, i + 1);
            glVertex2d(j, i + 1);
            glEnd();

            // to draw coin:
            if (maze[i][j] == COIN)
            {
                glColor3d(Colors::COIN_R, Colors::COIN_G, Colors::COIN_B);
                glBegin(GL_POLYGON);
                for (int angle = 0; angle < 360; angle += 30)
                {
                    double x = j + 0.5 + 0.15 * cos(angle * M_PI / 180);
                    double y = i + 0.5 + 0.15 * sin(angle * M_PI / 180);
                    glVertex2d(x, y);
                }
                glEnd();
            }
        }
    }
}

/**
 * Update game logic - move entities and check collisions
 */
void UpdateGame()
{
    if (!gameRunning) return;

    frameCounter++;
    if (frameCounter >= MOVE_FREQUENCY)
    {
        frameCounter = 0;

        //Move Pacman using limited-depth BFS
        pacman->MovePacman(maze, ghosts, MAZE_SIZE);

        //Move ghosts using A* algorithm
        for (int i = 0; i < 3; i++)
        {
            ghosts[i]->MoveGhost(maze, pacman->getRow(), pacman->getCol(), MAZE_SIZE);
        }

        //Check if Pacman collected a coin:
        if (maze[pacman->getRow()][pacman->getCol()] == COIN)
        {
            maze[pacman->getRow()][pacman->getCol()] = SPACE;
            collectedCoins++;
            cout << "Coin collected! Total: " << collectedCoins << "/" << totalCoins << endl;
        }

        //Check if Pacman was caught by any ghost:
        for (int i = 0; i < 3; i++)
        {
            if (ghosts[i]->getRow() == pacman->getRow() &&
                ghosts[i]->getCol() == pacman->getCol())
            {
                cout << "Game Over! Pacman was caught by Ghost " << (i + 1) << "!" << endl;
                gameRunning = false;
                return;
            }
        }

        //Check if all coins collected
        if (collectedCoins >= totalCoins)
        {
            cout << "Victory!!! All coins collected!" << endl;
            gameRunning = false;
        }
    }
}

/**
 * Main display function
 */
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    ShowMaze();

    //Show Pacman
    pacman->Show();

    //show ghosts
    for (int i = 0; i < 3; i++)
    {
        ghosts[i]->Show();
    }

    glutSwapBuffers();
}

/**
 * Idle function:
 */
void idle()
{
    UpdateGame();
    glutPostRedisplay();
}

/**
 * Keyboard handler for game control:
 */
void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case ' '://space for new game
    {
        //for restart game: 
        collectedCoins = 0;
        gameRunning = true;
        frameCounter = 0;
        delete pacman;
        for (int i = 0; i < 3; i++)
            delete ghosts[i];

        //keep generating mazes until we get a fully connected one
        int attempts = 0;
        do {
            InitMaze();
            attempts++;
            if (attempts > 10) break; //to prevent infinite loop
        } while (!IsConnected(maze, 1, 1, MAZE_SIZE - 2, MAZE_SIZE - 2) ||
            !IsConnected(maze, 1, 1, MAZE_SIZE - 2, 1) ||
            !IsConnected(maze, 1, 1, 1, MAZE_SIZE - 2));

        InitGameEntities();
        cout << "Game restarted with connected maze! (Attempts: " << attempts << ")" << endl;
    }
    break;
    case 27: // the "ESC" button
        exit(0);
        break;
    }
}

/**
 * Main function
 */
int main(int argc, char* argv[])
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("AI Pacman Game - A* vs Limited BFS");

    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutKeyboardFunc(keyboard);

    init();

    cout << "=== AI PACMAN GAME ===" << endl;
    cout << "3 Ghosts chase Pacman using A* algorithm" << endl;
    cout << "Pacman uses Limited-Depth-BFS to escape and collect coins" << endl;
    cout << "Press 'SPACE' to restart, 'ESC' to exit" << endl;
    cout << "Game starting..." << endl;

    glutMainLoop();

    return 0;
}