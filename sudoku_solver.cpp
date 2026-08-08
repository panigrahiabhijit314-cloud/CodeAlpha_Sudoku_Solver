#include <iostream>
using namespace std;

// Size of the Sudoku grid
#define N 9

// Function to print the Sudoku grid
void printGrid(int grid[N][N]) {
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            cout << grid[row][col] << " ";
        }
        cout << "\n";
    }
}

// Function to check if placing a number is valid based on Sudoku rules
bool isSafe(int grid[N][N], int row, int col, int num) {
    // 1. Check if we find the same number in the similar row
    for (int x = 0; x <= 8; x++) {
        if (grid[row][x] == num) {
            return false;
        }
    }

    // 2. Check if we find the same number in the similar column
    for (int x = 0; x <= 8; x++) {
        if (grid[x][col] == num) {
            return false;
        }
    }

    // 3. Check if we find the same number in the particular 3x3 matrix
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i + startRow][j + startCol] == num) {
                return false;
            }
        }
    }
    return true; // Safe to place the number
}

// Backtracking algorithm to solve the Sudoku puzzle
bool solveSudoku(int grid[N][N], int row, int col) {
    // If we have reached the 8th row and 9th column, we are done
    if (row == N - 1 && col == N) {
        return true;
    }

    // Check if column value becomes 9, move to next row and column start from 0
    if (col == N) {
        row++;
        col = 0;
    }

    // Check if the current position already contains a number (>0)
    // If so, iterate for the next column
    if (grid[row][col] > 0) {
        return solveSudoku(grid, row, col + 1);
    }

    // Try placing numbers from 1 to 9 in the empty cell
    for (int num = 1; num <= N; num++) {
        
        // If it is safe to place the number
        if (isSafe(grid, row, col, num)) {
            
            // Place the number
            grid[row][col] = num;
            
            // Recursively check for the next cell
            if (solveSudoku(grid, row, col + 1)) {
                return true;
            }
        }
        // If placing 'num' doesn't lead to a solution, backtrack (remove number)
        grid[row][col] = 0;
    }
    return false; // Triggers backtracking
}

int main() {
    cout << "======================================\n";
    cout << "     CodeAlpha Sudoku Solver Task     \n";
    cout << "======================================\n\n";

    // 0 represents empty cells in the Sudoku grid
    int grid[N][N] = {
        {3, 0, 6, 5, 0, 8, 4, 0, 0},
        {5, 2, 0, 0, 0, 0, 0, 0, 0},
        {0, 8, 7, 0, 0, 0, 0, 3, 1},
        {0, 0, 3, 0, 1, 0, 0, 8, 0},
        {9, 0, 0, 8, 6, 3, 0, 0, 5},
        {0, 5, 0, 0, 9, 0, 6, 0, 0},
        {1, 3, 0, 0, 0, 0, 2, 5, 0},
        {0, 0, 0, 0, 0, 0, 0, 7, 4},
        {0, 0, 5, 2, 0, 6, 3, 0, 0}
    };

    cout << "Original Unsolved Puzzle:\n";
    cout << "-------------------------\n";
    printGrid(grid);
    cout << "\nSolving puzzle using backtracking algorithm...\n\n";

    if (solveSudoku(grid, 0, 0)) {
        cout << "Solution Found:\n";
        cout << "---------------\n";
        printGrid(grid);
    } else {
        cout << "No solution exists for the given puzzle.\n";
    }

    return 0;
}
