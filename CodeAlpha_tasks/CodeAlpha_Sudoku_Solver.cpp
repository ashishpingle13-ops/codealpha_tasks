#include <iostream>
using namespace std;

#define N 9

void printBoard(int grid[N][N]) {
    cout << "\n--- Solved Sudoku ---" << endl;
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++)
            cout << grid[r][c] << " ";
        cout << endl;
    }
}

bool checkSafe(int grid[N][N], int row, int col, int num) {
    for (int x = 0; x < N; x++)
        if (grid[row][x] == num) return false;

    for (int x = 0; x < N; x++)
        if (grid[x][col] == num) return false;

    int startRow = row - row % 3;
    int startCol = col - col % 3;
    
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (grid[i + startRow][j + startCol] == num) return false;

    return true;
}

bool solve(int grid[N][N], int row, int col) {
    if (row == N - 1 && col == N) return true;
    if (col == N) { row++; col = 0; }

    if (grid[row][col] > 0) return solve(grid, row, col + 1);

    for (int num = 1; num <= N; num++) {
        if (checkSafe(grid, row, col, num)) {
            grid[row][col] = num;
            if (solve(grid, row, col + 1)) return true;
        }
        grid[row][col] = 0;
    }
    return false;
}

int main() {
    int board[N][N];

    cout << "--- Sudoku Solver ---" << endl;
    cout << "Enter the Sudoku grid (use 0 for empty cells)." << endl;
    cout << "Please enter numbers row by row (space separated):" << endl;

    for (int i = 0; i < N; i++) {
        cout << "Enter 9 numbers for Row " << (i + 1) << ": ";
        for (int j = 0; j < N; j++) {
            cin >> board[i][j];
        }
    }

    cout << "\nSolving..." << endl;

    if (solve(board, 0, 0))
        printBoard(board);
    else
        cout << "No solution exists for the given board." << endl;

    return 0;
}