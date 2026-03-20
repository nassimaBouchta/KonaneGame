#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "headers.h"

/* Creates the initial board with alternating black and white pieces */
void createBoard()
{
    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            board[i][j] = ((i + j) % 2 == 0) ? BLACK : WHITE;
        }
    }
}

/* Displays the board with column letters (A-G) and row numbers (1-7) */
void printBoard()
{
    for(int i = 0; i < SIZE; i++)
    {
        printf("\t%c", 'A' + i);
    }
    printf("\n");
    printf(" ____________________________________________________________");

    for(int i = 0; i < SIZE; i++)
    {
        printf("\n");
        printf("\t|\n");
        printf("%d\t|", i + 1);
        for(int j = 0; j < SIZE; j++)
        {
            printf("%c\t", board[i][j]);
        }
    }
    printf("\n");
}
