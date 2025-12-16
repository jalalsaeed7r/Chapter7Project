#include <iostream>

const int N = 3;

//
// Function: initBoard
// Preconditions: board is a 3x3 char array
// Postconditions: all cells set to ' '
//
void initBoard(char board[N][N]) {
    for (int r = 0; r < N; ++r)
        for (int c = 0; c < N; ++c)
            board[r][c] = ' ';
}

//
// Function: displayBoard
// Preconditions: board initialized
// Postconditions: prints formatted board
//
void displayBoard(const char board[N][N]) {
    std::cout << "\n";
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            std::cout << " " << (board[r][c] == ' ' ? '_' : board[r][c]) << " ";
            if (c < N - 1) std::cout << "|";
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}

//
// Function: isValidMove
// Preconditions: 0 <= r,c < 3
// Postconditions: returns true if empty space
//
bool isValidMove(const char board[N][N], int r, int c) {
    if (r < 0 || r >= N || c < 0 || c >= N) return false;
    return board[r][c] == ' ';
}

//
// Function: placeMark
// Preconditions: isValidMove(board, r, c) == true
// Postconditions: board[r][c] = mark
//
void placeMark(char board[N][N], int r, int c, char mark) {
    board[r][c] = mark;
}

//
// Function: checkWin
// Preconditions: board has marks
// Postconditions: returns true if 'mark' has 3 in a row
//
bool checkWin(const char board[N][N], char mark) {
    // Rows
    for (int r = 0; r < N; ++r)
        if (board[r][0] == mark && board[r][1] == mark && board[r][2] == mark) return true;
    // Cols
    for (int c = 0; c < N; ++c)
        if (board[0][c] == mark && board[1][c] == mark && board[2][c] == mark) return true;
    // Diagonals
    if (board[0][0] == mark && board[1][1] == mark && board[2][2] == mark) return true;
    if (board[0][2] == mark && board[1][1] == mark && board[2][0] == mark) return true;
    return false;
}

//
// Function: checkTie
// Preconditions: no winner yet
// Postconditions: returns true if board full
//
bool checkTie(const char board[N][N]) {
    for (int r = 0; r < N; ++r)
        for (int c = 0; c < N; ++c)
            if (board[r][c] == ' ') return false;
    return true;
}

char switchPlayer(char mark) { return mark == 'X' ? 'O' : 'X'; }

int main() {
    char board[N][N];
    initBoard(board);
    char current = 'X';

    std::cout << "Tic-Tac-Toe: Enter row and column (0-2).\n";
    while (true) {
        displayBoard(board);
        std::cout << "Player " << current << ", enter row and column: ";
        int r, c;
        if (!(std::cin >> r >> c)) {
            std::cout << "Invalid input. Exiting.\n";
            break;
        }
        if (!isValidMove(board, r, c)) {
            std::cout << "Illegal move. Try again.\n";
            continue;
        }
        placeMark(board, r, c, current);

        if (checkWin(board, current)) {
            displayBoard(board);
            std::cout << "Player " << current << " wins!\n";
            break;
        }
        if (checkTie(board)) {
            displayBoard(board);
            std::cout << "It's a tie.\n";
            break;
        }
        current = switchPlayer(current);
    }
    return 0;
}
