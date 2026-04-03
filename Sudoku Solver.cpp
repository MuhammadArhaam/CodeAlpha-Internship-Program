#include <iostream>
#include <vector>
#include <string>
using namespace std;

const int SIZE = 9;
void printGrid(const vector<vector<int>>& grid, const vector<vector<bool>>& original) {
    cout << "\n  +-------+-------+-------+" << endl;
    for (int r = 0; r < SIZE; r++) {
        cout << "  | ";
        for (int c = 0; c < SIZE; c++) {
            if (grid[r][c] == 0)
                cout << ". ";
            else {
                
                if (!original[r][c])
                    cout << "[" << grid[r][c] << "]"[0] << grid[r][c] << " "; 
                else
                    cout << grid[r][c] << " ";
            }
            if ((c + 1) % 3 == 0) cout << "| ";
        }
        cout << "\n";
        if ((r + 1) % 3 == 0)
            cout << "  +-------+-------+-------+" << endl;
    }
}
void printGridFancy(const vector<vector<int>>& grid, const vector<vector<bool>>& isOriginal) {
    cout << "\n  +-------+-------+-------+" << endl;
    for (int r = 0; r < SIZE; r++) {
        cout << "  | ";
        for (int c = 0; c < SIZE; c++) {
            if (grid[r][c] == 0)
                cout << ". ";
            else if (isOriginal[r][c])
                cout << grid[r][c] << " ";     
            else
                cout << "\033[32m" << grid[r][c] << "\033[0m ";
            if ((c + 1) % 3 == 0) cout << "| ";
        }
        cout << "\n";
        if ((r + 1) % 3 == 0)
            cout << "  +-------+-------+-------+" << endl;
    }
}
bool isInRow(const vector<vector<int>>& g, int row, int num) {
    for (int c = 0; c < SIZE; c++)
        if (g[row][c] == num) return true;
    return false;
}

bool isInCol(const vector<vector<int>>& g, int col, int num) {
    for (int r = 0; r < SIZE; r++)
        if (g[r][col] == num) return true;
    return false;
}

bool isInBox(const vector<vector<int>>& g, int startRow, int startCol, int num) {
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            if (g[startRow + r][startCol + c] == num) return true;
    return false;
}

bool isSafe(const vector<vector<int>>& g, int row, int col, int num) {
    return !isInRow(g, row, num) &&
        !isInCol(g, col, num) &&
        !isInBox(g, row - row % 3, col - col % 3, num);
}
bool solveSudoku(vector<vector<int>>& grid) {
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (grid[r][c] == 0) {
                for (int num = 1; num <= 9; num++) {
                    if (isSafe(grid, r, c, num)) {
                        grid[r][c] = num;
                        if (solveSudoku(grid)) return true;
                        grid[r][c] = 0;
                    }
                }
                return false;
            }
        }
    }
    return true;
}
bool isValidPuzzle(const vector<vector<int>>& g) {
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            int val = g[r][c];
            if (val == 0) continue;
            vector<vector<int>> temp = g;
            temp[r][c] = 0;
            if (!isSafe(temp, r, c, val)) return false;
        }
    }
    return true;
}
int main() {
    cout << "        SUDOKU SOLVER       " << endl;

    cout << "  Enter the Sudoku puzzle row by row." << endl;
    cout << "  Use 0 or . for empty cells." << endl;
    cout << "  Separate digits with spaces.\n" << endl;

    vector<vector<int>> grid(SIZE, vector<int>(SIZE, 0));
    vector<vector<bool>> original(SIZE, vector<bool>(SIZE, false));
    cout << "  Load a built-in example puzzle? (y/n): ";
    char choice;
    cin >> choice;

    if (choice == 'y' || choice == 'Y') {
        
        vector<vector<int>> example = {
            {5,3,0, 0,7,0, 0,0,0},
            {6,0,0, 1,9,5, 0,0,0},
            {0,9,8, 0,0,0, 0,6,0},

            {8,0,0, 0,6,0, 0,0,3},
            {4,0,0, 8,0,3, 0,0,1},
            {7,0,0, 0,2,0, 0,0,6},

            {0,6,0, 0,0,0, 2,8,0},
            {0,0,0, 4,1,9, 0,0,5},
            {0,0,0, 0,8,0, 0,7,9}
        };
        grid = example;
    }
    else {
        cout << "\n  Enter 9 rows (9 digits each, space-separated):\n" << endl;
        for (int r = 0; r < SIZE; r++) {
            cout << "  Row " << (r + 1) << ": ";
            for (int c = 0; c < SIZE; c++) {
                string token;
                cin >> token;
                if (token == ".") grid[r][c] = 0;
                else {
                    int val = stoi(token);
                    if (val < 0 || val > 9) {
                        cout << "  [ERROR] Invalid value '" << val << "'. Use 0-9.\n";
                        return 1;
                    }
                    grid[r][c] = val;
                }
            }
        }
    }


    for (int r = 0; r < SIZE; r++)
        for (int c = 0; c < SIZE; c++)
            original[r][c] = (grid[r][c] != 0);

    if (!isValidPuzzle(grid)) {
        cout << "\n  [ERROR] The puzzle has conflicting clues and is unsolvable as entered.\n\n";
        return 1;
    }

    cout << "\n  Unsolved puzzle:" << endl;
    printGridFancy(grid, original);

    cout << "\n  Solving...\n";

    if (solveSudoku(grid)) {
        cout << "\n  [SUCCESS] Puzzle solved! (solver-filled cells shown in green)\n";
        printGridFancy(grid, original);
    }
    else {
        cout << "\n  [ERROR] No solution exists for this puzzle.\n";
    }

    cout << endl;
    return 0;
}