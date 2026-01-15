#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// --- Game Constants ---
// Feel free to change these for larger boards or different difficulties.
#define ROWS 10
#define COLS 10
#define MINES 15

// Cell Representations internally
#define MINE -1
#define EMPTY 0

// Cell Representations for Display
#define HIDDEN '#'
#define FLAGGED 'F'
#define REVEALED_MINE '*'

// Global 2D Arrays (Simple Data Structures)
// 'solutionBoard' holds actual values: -1 for mine, 0-8 for neighbor counts.
int solutionBoard[ROWS][COLS];
// 'displayBoard' holds what the user sees: '#', 'F', or digits '0'-'8'.
char displayBoard[ROWS][COLS];

int minesLeft;
bool gameOver;
bool gameWon;

// --- Helper Function Prototypes ---
void initializeGame();
void placeMines();
void calculateNumbers();
void printBoard(bool showMines);
bool isValidCoordinate(int r, int c);
void processMove(char action, int r, int c);
void checkWinCondition();
void revealAllMines();

// --- Main Function ---
int main()
{
    // Seed random number generator for different mine placement each time
    srand(time(NULL));

    initializeGame();

    printf("Welcome to Simple Console Minesweeper!\n");
    printf("Grid Size: %dx%d, Mines: %d\n\n", ROWS, COLS, MINES);

    while (!gameOver && !gameWon)
    {
        printBoard(false); // false = hide unrevealed mines

        printf("\nMines remaining to flag: %d\n", minesLeft);
        printf("Enter action [r=reveal, f=flag] followed by row and col numbers.\n");
        printf("Example: 'r 3 4' reveals row 3, col 4. 'f 1 2' flags row 1, col 2.\n");
        printf("> ");

        char action;
        int r, c;
        // Read inputs and validate that numbers were entered correctly
        if (scanf(" %c %d %d", &action, &r, &c) != 3)
        {
            printf("Invalid input format. Try again.\n");
            // Clear input buffer to prevent infinite loop on bad input
            while (getchar() != '\n')
                ;
            continue;
        }

        // Adjust for 0-based indexing if user enters 1-based coordinates.
        // (Currently assumes user enters 0-based coordinates as shown on axis labels)

        if (!isValidCoordinate(r, c))
        {
            printf("Coordinates out of range! Try numbers between 0 and %d.\n", ROWS - 1);
        }
        else
        {
            processMove(action, r, c);
            checkWinCondition();
        }
    }

    // Final Game State Display
    printBoard(true); // true = show where all the mines were

    if (gameWon)
    {
        printf("\nCongratulations! You cleared all mines!\n");
    }
    else
    {
        printf("\nGame Over! You hit a mine.\n");
    }

    printf("Press Enter to exit...");
    getchar();
    getchar(); // Catch stray enter and wait for input

    return 0;
}

// --- Implementation of Helper Functions ---

// Initializes boards and variables to starting state
void initializeGame()
{
    gameOver = false;
    gameWon = false;
    minesLeft = MINES;

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            solutionBoard[i][j] = EMPTY;
            displayBoard[i][j] = HIDDEN;
        }
    }
    placeMines();
    calculateNumbers();
}

// Randomly places mines on the solution board
void placeMines()
{
    int placed = 0;
    while (placed < MINES)
    {
        int r = rand() % ROWS;
        int c = rand() % COLS;

        // Only place a mine if there isn't one there already
        if (solutionBoard[r][c] != MINE)
        {
            solutionBoard[r][c] = MINE;
            placed++;
        }
    }
}

// Calculates how many mines are adjacent to non-mine cells
void calculateNumbers()
{
    // Direction arrays for the 8 neighboring cells (horiz, vert, diag)
    // N, S, E, W, NE, NW, SE, SW
    int dr[] = {-1, 1, 0, 0, -1, -1, 1, 1};
    int dc[] = {0, 0, 1, -1, 1, -1, 1, -1};

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            // If this cell is a mine, skip it
            if (solutionBoard[i][j] == MINE)
                continue;

            int neighborMines = 0;
            // Check all 8 neighbors
            for (int k = 0; k < 8; k++)
            {
                int ni = i + dr[k];
                int nj = j + dc[k];

                // Ensure neighbor is within grid bounds
                if (isValidCoordinate(ni, nj))
                {
                    if (solutionBoard[ni][nj] == MINE)
                    {
                        neighborMines++;
                    }
                }
            }
            solutionBoard[i][j] = neighborMines;
        }
    }
}

// Displays the board to the console with axis labels
void printBoard(bool showMines)
{
    // Print column header numbers
    printf("\n   ");
    for (int j = 0; j < COLS; j++)
    {
        printf(" %d ", j);
    }
    printf("\n");
    printf("   +");
    for (int j = 0; j < COLS; j++)
        printf("---");
    printf("+\n");

    for (int i = 0; i < ROWS; i++)
    {
        printf(" %d |", i); // Row header number
        for (int j = 0; j < COLS; j++)
        {
            char displayChar = displayBoard[i][j];

            // If game is over and we want to show mines
            if (showMines && solutionBoard[i][j] == MINE && displayChar != FLAGGED)
            {
                printf(" * ");
            }
            // Special handling for revealed zero (make it look empty)
            else if (displayChar == '0')
            {
                printf(" . ");
            }
            // Normal display character
            else
            {
                printf(" %c ", displayChar);
            }
        }
        printf("|\n");
    }
    printf("   +");
    for (int j = 0; j < COLS; j++)
        printf("---");
    printf("+\n");
}

// Checks if coordinates are inside the grid boundaries
bool isValidCoordinate(int r, int c)
{
    return (r >= 0 && r < ROWS && c >= 0 && c < COLS);
}

// Handles the user's chosen action (Reveal or Flag)
void processMove(char action, int r, int c)
{
    // --- FLAGGING ACTION ---
    if (action == 'f' || action == 'F')
    {
        if (displayBoard[r][c] == HIDDEN)
        {
            displayBoard[r][c] = FLAGGED;
            minesLeft--;
        }
        else if (displayBoard[r][c] == FLAGGED)
        {
            displayBoard[r][c] = HIDDEN;
            minesLeft++;
        }
        else
        {
            printf("Cannot flag a revealed cell.\n");
        }
    }
    // --- REVEALING ACTION ---
    else if (action == 'r' || action == 'R')
    {
        if (displayBoard[r][c] == FLAGGED)
        {
            printf("Unflag this cell before revealing.\n");
        }
        else if (displayBoard[r][c] != HIDDEN)
        {
            printf("Cell already revealed.\n");
        }
        else
        {
            // Check what was hit
            if (solutionBoard[r][c] == MINE)
            {
                displayBoard[r][c] = REVEALED_MINE;
                gameOver = true;
                revealAllMines();
            }
            else
            {
                // Convert integer number to char digit for display
                // '0' is ASCII 48. Adding the number gives the ASCII digit.
                displayBoard[r][c] = solutionBoard[r][c] + '0';

                /* Note: To keep it simple and avoid recursion,
                   this version does NOT automatically clear surrounding zeros.
                   You must reveal them manually. This meets the "no complex data structure"
                   constraint strictly. */
            }
        }
    }
    else
    {
        printf("Unknown action: '%c'. Use 'r' or 'f'.\n", action);
    }
}

// Checks if the player has won
void checkWinCondition()
{
    int unrevealedSafeCells = 0;
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            // If a cell is not a mine, AND it is still hidden or flagged
            if (solutionBoard[i][j] != MINE &&
                (displayBoard[i][j] == HIDDEN || displayBoard[i][j] == FLAGGED))
            {
                unrevealedSafeCells++;
            }
        }
    }

    // If there are no safe cells left hidden, the player wins!
    if (unrevealedSafeCells == 0)
    {
        gameWon = true;
    }
}

// Called on loss to show where all mines were
void revealAllMines()
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (solutionBoard[i][j] == MINE)
            {
                // Don't overwrite a correctly placed flag, looks nicer
                if (displayBoard[i][j] != FLAGGED)
                {
                    displayBoard[i][j] = REVEALED_MINE;
                }
            }
        }
    }
}