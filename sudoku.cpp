#include <iostream>
using namespace std;

// used to print the sudoku grid
void printSudoku(int sudoku[9][9]) {

    cout << "+-------+-------+-------+" << endl;
    for (int row = 0; row < 9; row++) {
        cout << "| ";
        for (int col = 0; col < 9; col++) {
            cout << sudoku[row][col] << " ";
            if ((col + 1) % 3 == 0 && col < 8) {
                cout << "| ";
            }   
        }
        cout << "|";
        if ((row + 1) % 3 == 0 && row < 8) {
            cout << endl;
            cout << "+-------+-------+-------+" << endl;
        }
        else {
            cout << endl;
        }
    }
    cout << "+-------+-------+-------+" << endl;
}

// used to input the sudoku grid
void inputSudoku(int sudoku[9][9]) {
    cout << "Enter the Sudoku puzzle (9x9 grid, use 0 for empty cells):" << endl;
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            cin >> sudoku[row][col];
        }
    }
}

// check if num can be placed at sudoku[row][col]
bool isValid(int sudoku[9][9], int row, int col, int num) {
    int left_row = (row / 3) * 3;
    int left_col = (col / 3) * 3;

    // check the 3x3 box
    for (int i = left_row; i < left_row + 3; i++) {
        for (int j = left_col; j < left_col + 3; j++) {
            if (sudoku[i][j] == num) {
                return false;
            }
        }
    }
    // check the row
    for (int i = 0; i < 9; i++) {
        if (sudoku[row][i] == num) {
            return false;
        }
    }

    // check the column
    for (int i = 0; i < 9; i++) {
        if (sudoku[i][col] == num) {
            return false;
        }
    }

    return true;

}


// find an empty cell in the sudoku grid
bool findEmptyCell(int sudoku[9][9], int &row, int &col) {
    for (row = 0; row < 9; row++) {
        for (col = 0; col < 9; col++) {
            if (sudoku[row][col] == 0) {
                return true;
            }
        }
    }
    return false;
}

// solve the sudoku puzzle
bool solveSudoku(int sudoku[9][9]) {
    int row, col;

    if (!findEmptyCell(sudoku, row, col)) {
        return true; // if true puzzle solved
    }
    
    for (int num = 1; num <= 9; num++) {
        if (isValid(sudoku, row, col, num)) {
            sudoku[row][col] = num;

            if (solveSudoku(sudoku)) {
                return true;
            }

            sudoku[row][col] = 0; //backtrack
        }
    }
    
    return false; //trigger backtracking
}

int main() {
    int sudoku[9][9] = {};
    inputSudoku(sudoku);
    
    cout << "\nOriginal Puzzle:" << endl;
    printSudoku(sudoku);
    
    if (solveSudoku(sudoku)) {
        cout << "\nSolved Puzzle:" << endl;
        printSudoku(sudoku);
    } else {
        cout << "\nNo solution exists!" << endl;
    }
    
    return 0;
}