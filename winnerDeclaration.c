#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "headers.h"

/* Checks if a piece at the given position can make any legal jumps */
int pieceHasLegalJump(int row, int col, char playerColor)
{
    if(board[row][col] != playerColor)
        return 0;

    char opponentColor = (playerColor == BLACK) ? WHITE : BLACK;

    /* Check right direction */
    int c = col + 1;
    int foundOpponent = 0;

    /* Skip past opponent pieces */
    while(c < SIZE && board[row][c] == opponentColor)
    {
        foundOpponent = 1;
        c++;
    }

    /* Valid jump if we found opponents followed by empty space */
    if(foundOpponent && c < SIZE && board[row][c] == EMPTY)
        return 1;

    /* Check left direction */
    c = col - 1;
    foundOpponent = 0;

    while(c >= 0 && board[row][c] == opponentColor)
    {
        foundOpponent = 1;
        c--;
    }

    if(foundOpponent && c >= 0 && board[row][c] == EMPTY)
        return 1;

    /* Check down direction */
    int r = row + 1;
    foundOpponent = 0;

    while(r < SIZE && board[r][col] == opponentColor)
    {
        foundOpponent = 1;
        r++;
    }

    if(foundOpponent && r < SIZE && board[r][col] == EMPTY)
        return 1;

    /* Check up direction */
    r = row - 1;
    foundOpponent = 0;

    while(r >= 0 && board[r][col] == opponentColor)
    {
        foundOpponent = 1;
        r--;
    }

    if(foundOpponent && r >= 0 && board[r][col] == EMPTY)
        return 1;

    return 0;
}

/* Checks if a player has any legal moves on the board */
int hasLegalMoves(char playerColor)
{
    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            if(pieceHasLegalJump(i, j, playerColor))
                return 1;
        }
    }
    return 0;
}

/* Checks for game over and declares the winner */
int checkWin()
{
    char currentColor;
    char *currentPlayerName;

    /* Determine current player based on round number */
    if(ground % 2 == 0)
    {
        currentColor = (startingPlayer == 1) ? BLACK : WHITE;
        currentPlayerName = player1;
    }
    else
    {
        currentColor = (startingPlayer == 1) ? WHITE : BLACK;
        currentPlayerName = player2;
    }

    /* Check if current player has no moves */
    if(!hasLegalMoves(currentColor))
    {
        printf("\n");
        printf("  GAME OVER!\n");
        printf("%s has no legal moves remaining!\n", currentPlayerName);

        if(ground % 2 == 0)
            printf("%s WINS!\n", player2);
        else
            printf("%s WINS!\n", player1);

        return 1;
    }

    return 0;
}
