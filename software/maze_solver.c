#include <stdio.h>
#include <stdbool.h>

#define N 5 // Maze size

// Maze grid: 0 is an open path, 1 is a wall
int maze[N][N] = {
    {0, 1, 0, 0, 0},
    {0, 1, 0, 1, 0},
    {0, 0, 0, 1, 0},
    {1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0}
};

int solution[N][N]; // Matrix to store the final path

// Function to print the solution matrix
void printSolution() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", solution[i][j]);
        }
        printf("\n");
    }
}

// Function to check if x, y is a valid move
bool isSafe(int x, int y) {
    if (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 0)
        return true;
    return false;
}

// Core backtracking algorithm
bool solveMazeUtil(int x, int y) {
    // If destination is reached
    if (x == N - 1 && y == N - 1 && maze[x][y] == 0) {
        solution[x][y] = 1;
        return true;
    }

    if (isSafe(x, y)) {
        if (solution[x][y] == 1) return false; // Already visited

        solution[x][y] = 1; // Mark as part of solution path

        // Move Forward in X direction
        if (solveMazeUtil(x + 1, y)) return true;
        // Move Down in Y direction
        if (solveMazeUtil(x, y + 1)) return true;
        // Move Backward in X direction
        if (solveMazeUtil(x - 1, y)) return true;
        // Move Up in Y direction
        if (solveMazeUtil(x, y - 1)) return true;

        // If none of the above movements work then BACKTRACK
        solution[x][y] = 0;
        return false;
    }
    return false;
}

int main() {
    // Initialize solution matrix to all 0s
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            solution[i][j] = 0;

    if (solveMazeUtil(0, 0) == false) {
        printf("Solution doesn't exist\n");
    } else {
        printf("Path found:\n");
        printSolution();
    }
    return 0;
}
