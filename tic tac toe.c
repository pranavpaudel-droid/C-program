#include<stdio.h>

char board[3][3];  // 3x3 board for the game
char currentPlayer;

void initializeBoard() {
    // Fill the board with numbers to represent empty spots
    int i,j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            board[i][j] = '1' + i * 3 + j; // Fill with numbers 1-9
        }
    }
}

void printBoard() {
    // Print the Tic-Tac-Toe board
    int i,j;
    printf("\nTic-Tac-Toe Board\n");
    for ( i = 0; i < 3; i++) {
        for ( j = 0; j < 3; j++) {
            printf(" %c ", board[i][j]);
            if (j < 2) printf("|");
        }
        printf("\n");
        if (i < 2) {
            printf("---|---|---\n");
        }
    }
    printf("\n");
}

int isWinner() {
    // Check rows, columns, and diagonals for a winner
    int i;
    for ( i = 0; i < 3; i++) {
        // Check rows
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return 1;
        // Check columns
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i])
            return 1;
    }
    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return 1;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return 1;

    return 0; // No winner yet
}

int isBoardFull() {
    // Check if the board is full (no empty spots left)
    int i,j;
    for ( i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (board[i][j] != 'X' && board[i][j] != 'O') {
                return 0; // There's still an empty spot
            }
        }
    }
    return 1; // Board is full
}

void playerMove() {
    int choice;
    int validMove = 0;

    while (!validMove) {
        printf("Player %c, enter your move (1-9): ", currentPlayer);
        scanf("%d", &choice);

        // Check if the move is valid (should be between 1 and 9 and the spot should be unoccupied)
        if (choice >= 1 && choice <= 9) {
            int row = (choice - 1) / 3;
            int col = (choice - 1) % 3;

            if (board[row][col] != 'X' && board[row][col] != 'O') {
                board[row][col] = currentPlayer; // Make the move
                validMove = 1;
            } else {
                printf("Spot already taken! Try again.\n");
            }
        } else {
            printf("Invalid move! Enter a number between 1 and 9.\n");
        }
    }
}

int main() {
    int gameOver = 0;

    // Initialize the game board
    initializeBoard();

    // Set the first player
    currentPlayer = 'X';

    while (!gameOver) {
        // Print the board and ask for the current player's move
        printBoard();
        playerMove();

        // Check if the current player is a winner
        if (isWinner()) {
            printBoard();
            printf("Player %c wins!\n", currentPlayer);
            gameOver = 1;
        } else if (isBoardFull()) {
            // If the board is full and no winner, it's a draw
            printBoard();
            printf("It's a draw!\n");
            gameOver = 1;
        } else {
            // Switch player
            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        }
    }

    return 0;
}
