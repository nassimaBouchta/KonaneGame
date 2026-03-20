#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "headers.h"

/* Converts user input like "D4" to row and column indices */
int parseCoordinate(char input[], int *row, int *col)
{
    char letter;
    int number;

    if (sscanf(input, " %c%d", &letter, &number) != 2)
        return 0;

    if (letter >= 'a' && letter <= 'z')
        letter -= 32;

    *col = letter - 'A';
    *row = number - 1;

    if (*row < 0 || *row >= SIZE || *col < 0 || *col >= SIZE)
        return 0;

    return 1;
}

/* Checks if two positions are orthogonally adjacent */
int isAdjacent(int r1, int c1, int r2, int c2)
{
    return (abs(r1 - r2) == 1 && c1 == c2) ||
           (abs(c1 - c2) == 1 && r1 == r2);
}

/* Checks if a move is orthogonal (not diagonal) */
int isOrthogonal(int row, int col, int nextrow, int nextcol)
{
    if (row == nextrow && col == nextcol)
        return 0;

    return (row == nextrow || col == nextcol);
}

/* Checks if a position is valid for black's opening move */
int isValidBlackOpening(int row, int col)
{
    if ((row == 0 && col == 0) ||
            (row == 0 && col == SIZE - 1) ||
            (row == SIZE - 1 && col == 0) ||
            (row == SIZE - 1 && col == SIZE - 1))
        return 1;

    if (row == SIZE / 2 && col == SIZE / 2)
        return 1;

    return 0;
}

/* Handles player setup and announces whose turn it is */
int currentplayer(int round)
{
    if (ground == 0)
    {
        printf("what's your name?:\n ");
        scanf("%s", player1);

        printf("who are you playing against today? \n");
        scanf("%s", player2);

        srand(time(NULL));
        startingPlayer = (rand() % 2) + 1;

        if (startingPlayer == 1)
        {
            printf("\n%s is Black and starts.\n", player1);
            printf("%s is White.\n\n", player2);
            ground = 2;
        }
        else
        {
            printf("\n%s is Black and starts.\n", player2);
            printf("%s is White.\n\n", player1);
            ground = 1;
        }
    }
    else
    {
        if (ground % 2 == 0)
        {
            printf("%s! it's your turn to play\n", (startingPlayer == 1) ? player1 : player2);
            return 1;
        }
        else
        {
            printf("%s! it's your turn to play\n", (startingPlayer == 1) ? player2 : player1);
            return 2;
        }
    }

    return 0;
}

/* Executes a jump move and captures opponent pieces */
int executeJump(int row, int col, int nextrow, int nextcol)
{
    if(!isOrthogonal(row, col, nextrow, nextcol))
    {
        printf("These two are not orthogonal!\n");
        return 0;
    }

    if(board[nextrow][nextcol] != EMPTY)
    {
        printf("Destination must be empty!\n");
        return 0;
    }

    char playerPiece = board[row][col];

    /* Handle horizontal jump */
    if(row == nextrow)
    {
        int direction = (nextcol > col) ? 1 : -1;
        int distance = abs(nextcol - col);

        if(distance < 2)
        {
            printf("Must jump at least 2 spaces!\n");
            return 0;
        }

        /* Check that we're jumping over opponent pieces */
        for(int j = col + direction; j != nextcol; j += direction)
        {
            if(board[row][j] == playerPiece)
            {
                printf("Can only jump over opponent pieces!\n");
                return 0;
            }
        }

        board[nextrow][nextcol] = playerPiece;
        board[row][col] = EMPTY;

        /* Remove captured pieces */
        for(int j = col + direction; j != nextcol; j += direction)
        {
            board[row][j] = EMPTY;
        }

        return 1;
    }
    /* Handle vertical jump */
    else if(col == nextcol)
    {
        int direction = (nextrow > row) ? 1 : -1;
        int distance = abs(nextrow - row);

        if(distance < 2)
        {
            printf("Must jump at least 2 spaces!\n");
            return 0;
        }

        /* Check that we're jumping over opponent pieces */
        for(int i = row + direction; i != nextrow; i += direction)
        {
            if(board[i][col] == playerPiece)
            {
                printf("Can only jump over opponent pieces!\n");
                return 0;
            }
        }

        board[nextrow][nextcol] = playerPiece;
        board[row][col] = EMPTY;

        /* Remove captured pieces */
        for(int i = row + direction; i != nextrow; i += direction)
        {
            board[i][col] = EMPTY;
        }

        return 1;
    }

    return 0;
}

/* Performs a jump and checks if multi-jump is required */
int singleJump(int row, int col, int nextrow, int nextcol)
{
    char playerColor = board[row][col];

    if(!executeJump(row, col, nextrow, nextcol))
        return 0;

    /* Check if more jumps are available */
    if(pieceHasLegalJump(nextrow, nextcol, playerColor))
        return 2;

    return 1;
}
