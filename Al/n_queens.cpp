/**
 * Problem Statement: Constraint Satisfaction Problem
 * Algorithm: Backtracking + Branch and Bound
 * Problem: N-Queens
 * - Place N queens on NxN board
 * - No two queens attack each other
 * - Print all possible solutions
 */

#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Branch and Bound Arrays
vector<int> leftRow;
vector<int> upperDiagonal;
vector<int> lowerDiagonal;

// ─────────────────────────────────────
// Backtracking Function
// ─────────────────────────────────────
void solve(vector<vector<string>> &ans,
           vector<string> &board,
           int n,
           int col)
{

    // Base Case
    if (col == n)
    {
        ans.push_back(board);
        return;
    }

    // Try placing queen in each row
    for (int row = 0; row < n; row++)
    {

        // Check if safe using Branch and Bound
        if (leftRow[row] == 0 &&
            lowerDiagonal[row + col] == 0 &&
            upperDiagonal[n - 1 + col - row] == 0)
        {

            // Place Queen
            board[row][col] = 'Q';

            // Mark occupied
            leftRow[row] = 1;
            lowerDiagonal[row + col] = 1;
            upperDiagonal[n - 1 + col - row] = 1;

            // Recursive Call
            solve(ans, board, n, col + 1);

            // Backtracking
            board[row][col] = '.';

            // Unmark
            leftRow[row] = 0;
            lowerDiagonal[row + col] = 0;
            upperDiagonal[n - 1 + col - row] = 0;
        }
    }
}

// ─────────────────────────────────────
// Solve N-Queens
// ─────────────────────────────────────
vector<vector<string>> solveNQueens(int n)
{

    vector<vector<string>> ans;

    vector<string> board(n, string(n, '.'));

    // Initialize Branch and Bound arrays
    leftRow.resize(n, 0);

    upperDiagonal.resize(2 * n - 1, 0);

    lowerDiagonal.resize(2 * n - 1, 0);

    solve(ans, board, n, 0);

    return ans;
}

// ─────────────────────────────────────
// Print Board
// ─────────────────────────────────────
void printBoard(vector<string>& board, int solutionNo)
{

    cout << "Solution " << solutionNo << ":\n";

    for (int i = 0; i < board.size(); i++)
    {

        for (int j = 0; j < board.size(); j++)
        {
            cout << board[i][j] << " ";
        }

        cout << "\n";
    }

    cout << "\n";
}

// ─────────────────────────────────────
// MAIN
// ─────────────────────────────────────
int main()
{

    cout << "=== N-Queens Problem ===\n";
    cout << "Using Backtracking + Branch and Bound\n\n";

    int n;

    cout << "Enter value of N: ";
    cin >> n;

    vector<vector<string>> ans = solveNQueens(n);

    cout << "\nTotal Solutions for "
         << n
         << "-Queens: "
         << ans.size()
         << "\n";

    cout << "=====================================\n\n";

    for (int i = 0; i < ans.size(); i++)
    {
        printBoard(ans[i], i + 1);
    }

    return 0;
}