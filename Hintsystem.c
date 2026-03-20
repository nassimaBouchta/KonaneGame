#include <stdio.h>
#include "headers.h"

/* This function is defined in playingPhaseAdvancedAI.c */
extern Move findBestMove(char aiColor);

/* Provides a hint by calling the advanced AI to find the best move */
void getHint(char playerColor, int *fromRow, int *fromCol, int *toRow, int *toCol)
{
    Move bestMove = findBestMove(playerColor);

    *fromRow = bestMove.fromRow;
    *fromCol = bestMove.fromCol;
    *toRow = bestMove.toRow;
    *toCol = bestMove.toCol;
}
