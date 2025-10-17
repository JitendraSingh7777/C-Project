#include <iostream>
using namespace std;

void displayBoard(char board[3][3]);
bool makeMove(char board[3][3], int move, char player);
bool checkWin(char board[3][3], char player);
bool checkDraw(char board[3][3]);
void resetBoard(char board[3][3]);

int main() {
    char board[3][3];
    char currentPlayer = 'X';
    char playAgain = 'y';
    bool gameOver = false;

    cout << "=== TIC-TAC-TOE GAME ===\n";
    cout << "Player 1: X\nPlayer 2: O\n\n";

    while (playAgain == 'y' || playAgain == 'Y') {
        resetBoard(board);
        gameOver = false;
        currentPlayer = 'X';

        while (!gameOver) {
            displayBoard(board);

            int move;
            cout << "Player " << currentPlayer << ", enter your move (1-9): ";
            cin >> move;

            if (!makeMove(board, move, currentPlayer)) {
                cout << "Invalid move! Try again.\n";
                continue;
            }

            if (checkWin(board, currentPlayer)) {
                displayBoard(board);
                cout << "?? Player " << currentPlayer << " wins! ??\n";
                gameOver = true;
            } else if (checkDraw(board)) {
                displayBoard(board);
                cout << "It's a draw! ??\n";
                gameOver = true;
            } else {
                currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
            }
        }

        cout << "\nDo you want to play again? (y/n): ";
        cin >> playAgain;
    }

    cout << "\nThanks for playing Tic-Tac-Toe!\n";
    return 0;
}

void displayBoard(char board[3][3]) {
    cout << "\n";
    for (int i = 0; i < 3; i++) {
        cout << " ";
        for (int j = 0; j < 3; j++) {
            cout << board[i][j];
            if (j < 2) cout << " | ";
        }
        cout << "\n";
        if (i < 2) cout << "---+---+---\n";
    }
    cout << "\n";
}


bool makeMove(char board[3][3], int move, char player) {
    if (move < 1 || move > 9) return false;

    int row = (move - 1) / 3;
    int col = (move - 1) % 3;

    if (board[row][col] != ' ') return false;

    board[row][col] = player;
    return true;
}

bool checkWin(char board[3][3], char player) {
    for (int i = 0; i < 3; i++) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player))
            return true;
    }


    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player))
        return true;

    return false;
}

// Function to check for a draw
bool checkDraw(char board[3][3]) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == ' ')
                return false;
    return true;
}

// Function to reset the board
void resetBoard(char board[3][3]) {
    int cell = 1;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = ' ';
}
