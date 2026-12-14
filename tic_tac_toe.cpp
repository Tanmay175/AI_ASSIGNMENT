// Aim: To implement the Tic-Tac-Toe game using the Minimax algorithm.z
#include <iostream>
#include <algorithm>
using namespace std;

char board[3][3] = {
    {'-', '-', '-'},
    {'-', '-', '-'},
    {'-', '-', '-'}
};

void printBoard() {

    cout << "\n";

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << board[i][j] << " ";
        }
        cout << endl;
    }

    cout << endl;
}

bool checkWin(char player) {

    for (int i = 0; i < 3; i++) {

        if (board[i][0] == player &&
            board[i][1] == player &&
            board[i][2] == player)
            return true;

        if (board[0][i] == player &&
            board[1][i] == player &&
            board[2][i] == player)
            return true;
    }

    if (board[0][0] == player &&
        board[1][1] == player &&
        board[2][2] == player)
        return true;

    if (board[0][2] == player &&
        board[1][1] == player &&
        board[2][0] == player)
        return true;

    return false;
}

bool isFull() {

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == '-')
                return false;
        }
    }

    return true;
}

int minimax(bool isMaximizing) {

    if (checkWin('O'))
        return 10;

    if (checkWin('X'))
        return -10;

    if (isFull())
        return 0;

    if (isMaximizing) {

        int bestScore = -1000;

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {

                if (board[i][j] == '-') {

                    board[i][j] = 'O';

                    int score = minimax(false);

                    board[i][j] = '-';

                    bestScore = max(bestScore, score);
                }
            }
        }

        return bestScore;
    }
    else {

        int bestScore = 1000;

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {

                if (board[i][j] == '-') {

                    board[i][j] = 'X';

                    int score = minimax(true);

                    board[i][j] = '-';

                    bestScore = min(bestScore, score);
                }
            }
        }

        return bestScore;
    }
}

void computerMove() {

    int bestScore = -1000;
    int bestRow = -1, bestCol = -1;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (board[i][j] == '-') {

                board[i][j] = 'O';

                int score = minimax(false);

                board[i][j] = '-';

                if (score > bestScore) {
                    bestScore = score;
                    bestRow = i;
                    bestCol = j;
                }
            }
        }
    }

    if (bestRow != -1)
        board[bestRow][bestCol] = 'O';
}

int main() {

    int row, col;

    cout << "TIC-TAC-TOE: HUMAN VS COMPUTER\n";
    cout << "You are X and Computer is O.\n";

    while (true) {

        printBoard();

        cout << "Enter row and column (1-3): ";
        cin >> row >> col;

        if (row < 1 || row > 3 ||
            col < 1 || col > 3 ||
            board[row - 1][col - 1] != '-') {

            cout << "Invalid move! Try again.\n";
            continue;
        }

        board[row - 1][col - 1] = 'X';

        if (checkWin('X')) {
            printBoard();
            cout << "Congratulations! You win!\n";
            break;
        }

        if (isFull()) {
            printBoard();
            cout << "Game Draw!\n";
            break;
        }

        computerMove();

        cout << "Computer has made its move.\n";

        if (checkWin('O')) {
            printBoard();
            cout << "Computer wins!\n";
            break;
        }

        if (isFull()) {
            printBoard();
            cout << "Game Draw!\n";
            break;
        }
    }

    return 0;
}
